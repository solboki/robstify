/**
 * Robstify. Derived from Hutspot, Copyright (C) 2018 Willem-Jan de Hoog
 *
 * License: MIT
 */

#ifdef QT_QML_DEBUG
#include <QtQuick>
#else
#include <QQuickView>
#include <QQmlContext>
#include <QGuiApplication>
#include <QTranslator>
#include <QDebug>
#endif

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QStandardPaths>

#include <sailfishapp.h>

#include "IconProvider.h"
#include "spotify.h"
#include "spmdns.h"
#include "connect/spconnect.h"
#include "qdeclarativeprocess.h"
#include "systemutil.h"
#include "networkfix.h"

// Robstify was a fork of Hutspot before it got its own name. On the first
// start, take over the Spotify session and the settings of that fork so that
// nothing has to be entered again. The files of Hutspot are left untouched.
static void adoptHutspotData()
{
    const QString config = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation);
    const QString oldSession = config + "/wdehoog/hutspot.conf";
    const QString newSession = config + "/solboki/robstify.conf";
    if (!QFileInfo::exists(newSession) && QFileInfo::exists(oldSession)) {
        QDir().mkpath(config + "/solboki");
        if (QFile::copy(oldSession, newSession))
            QFile::setPermissions(newSession, QFile::ReadOwner | QFile::WriteOwner);
    }

    // Settings (dconf): copied once, only while Robstify has none of its own.
    // The queue playlist keeps the name it had, since it exists on Spotify.
    QProcess copy;
    copy.start("/bin/sh", QStringList() << "-c" <<
        "old=$(dconf dump /hutspot/ 2>/dev/null); [ -n \"$old\" ] || exit 0; "
        "[ -z \"$(dconf dump /robstify/ 2>/dev/null)\" ] || exit 0; "
        "printf '%s\\n' \"$old\" "
        "| sed 's/^hutspot_queue_playlist_name=/queue_playlist_name=/' "
        "| dconf load /robstify/; "
        "[ -n \"$(dconf read /robstify/queue_playlist_name)\" ] "
        "|| dconf write /robstify/queue_playlist_name \"'Hutspot Queue'\"");
    copy.waitForFinished(5000);
}

int main(int argc, char *argv[])
{
    QGuiApplication * app = SailfishApp::application(argc,argv);
    QQuickView * view = SailfishApp::createView();

    QCoreApplication::setOrganizationName("solboki");
    QCoreApplication::setOrganizationDomain("solboki");
    QCoreApplication::setApplicationName("robstify");
    QCoreApplication::setApplicationVersion(APP_VERSION);
    adoptHutspotData();

    QString buildDateTime;
    buildDateTime.append(__DATE__);
    buildDateTime.append(" ");
    buildDateTime.append(__TIME__);
    view->rootContext()->setContextProperty("BUILD_DATE_TIME", buildDateTime);
    view->rootContext()->setContextProperty("APP_VERSION", QString(APP_VERSION));

    Spotify spotify;
    view->rootContext()->setContextProperty("spotify", &spotify);

    qmlRegisterUncreatableType<QDeclarativeProcessEnums>("org.hildon.components", 1, 0, "Processes", "");
    qmlRegisterType<QDeclarativeProcess>("org.hildon.components", 1, 0, "Process");

    // custom icon loader
    QQmlEngine *engine = view->engine();
    // network requests keep working after a network switch (see networkfix.h)
    engine->setNetworkAccessManagerFactory(new NetworkFixFactory);
    watchNetworkChanges();
    engine->addImageProvider(QLatin1String("robstify-icons"), new IconProvider);

    SPMDNS spMdns;
    view->rootContext()->setContextProperty("spMdns", &spMdns);

    SPConnect spConnect;
    view->rootContext()->setContextProperty("spConnect", &spConnect);

    qmlRegisterUncreatableType<SystemUtilEnums>("SystemUtils", 1, 0, "SystemUtils", "");
    SystemUtil systemUtil;
    view->rootContext()->setContextProperty("sysUtil", &systemUtil);

    view->setSource(SailfishApp::pathTo("qml/robstify.qml"));
    view->show();

    return app->exec();
}
