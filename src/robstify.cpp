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
#include <QLocale>
#include <QTranslator>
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

// Sailfish looks for robstify-<language>.qm and robstify-<language>_<country>.qm.
// That misses the catalogues named after a script (zh_Hans, zh_Hant) and a few
// languages known under several codes, so the right one is chosen here.
static QString catalogue()
{
    QString locale = QString::fromLatin1(qgetenv("LANG")).section('.', 0, 0).section('@', 0, 0);
    if (locale.isEmpty() || locale == "C" || locale == "POSIX")
        locale = QLocale().name();
    const QString language = locale.section('_', 0, 0).toLower();
    const QString rest = locale.section('_', 1).toUpper();
    if (language == "zh") {
        if (rest.contains("HK"))
            return "zh_HK";
        if (rest.contains("HANT") || rest.contains("TW") || rest.contains("MO"))
            return "zh_Hant";
        return "zh_Hans";
    }
    if (language == "no" || language == "nn")
        return "nb";
    if (language == "in")
        return "id";
    if (language == "iw")
        return "he";
    return language;
}

int main(int argc, char *argv[])
{
    QGuiApplication * app = SailfishApp::application(argc,argv);
    QQuickView * view = SailfishApp::createView();

    QTranslator *translator = new QTranslator(app);
    if (translator->load("robstify-" + catalogue(), SailfishApp::pathTo("translations").toLocalFile())) {
        app->installTranslator(translator);
        qDebug() << "interface language:" << catalogue();
    } else {
        delete translator;
    }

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
