#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QDesktopServices>
#include <QDebug>

#include <QRegExp>
#include <QSettings>

#include "spotify.h"

#include "o2/o0globals.h"
#include "o2/o2requestor.h"
#include "o2/o0settingsstore.h"

//#error Setup your Spotify application "https://beta.developer.spotify.com/dashboard/applications"
const char O2_CONSUMER_KEY[] = "388f2d2f105b45ef95e159ac87ef5733";
const char O2_CONSUMER_SECRET[] = "c926747234ef4fc8aefb2759f2c3d571";
const int localPort = 8888;

const char O2_REPLY_CONTENT[] =
"<!DOCTYPE html>"
"<html>"
"<head>"
"<style type=\"text/css\">"
"  h1 {text-align: center;}"
"</style>"
"</head>"
"<body>"
"<h1>Robstify</h1>"
"<br>"
"<h1>Spotify authorization redirected</h1>"
"<br>"
"<h1>You can close this page and return to the App.</h1>"
"</body>"
"</html>";

Spotify::Spotify(QObject *parent) : QObject(parent)
{
    o2Spotify = new O2Spotify(this);
    applyClientId();
    o2Spotify->setLocalPort(localPort);

    // Create a store object for writing the received tokens
    O0SettingsStore *store = new O0SettingsStore(O2_ENCRYPTION_KEY);
    store->setGroupKey("spotify");
    o2Spotify->setGrantFlow(O2::GrantFlowAuthorizationCode);
    o2Spotify->setStore(store);
    o2Spotify->setReplyContent(O2_REPLY_CONTENT);

    // Connect signals
    connect(o2Spotify, SIGNAL(linkedChanged()), this, SLOT(onLinkedChanged()));
    connect(o2Spotify, SIGNAL(linkingFailed()), this, SLOT(onLinkingFailed()));
    connect(o2Spotify, SIGNAL(linkingSucceeded()), this, SLOT(onLinkingSucceeded()));
    connect(o2Spotify, SIGNAL(openBrowser(QUrl)), this, SLOT(onOpenBrowser(QUrl)));
    connect(o2Spotify, SIGNAL(closeBrowser()), this, SLOT(onCloseBrowser()));
    connect(o2Spotify, SIGNAL(refreshFinished(QNetworkReply::NetworkError, QString)), this, SLOT(onRefreshFinished(QNetworkReply::NetworkError, QString)));

}

void Spotify::doO2Auth(const QString &scope) {
    if (scope.length() > 0)
        o2Spotify->setScope(scope);

    qDebug() << "Starting OAuth...";
    o2Spotify->unlink();
    o2Spotify->link();
}

QString Spotify::getUserName() {
    if(o2Spotify)
        return o2Spotify->username();
    return "";
}

QString Spotify::getToken() {
    if(o2Spotify)
        return o2Spotify->token();
    return "";
}

void Spotify::refreshToken() {
    if(o2Spotify)
        o2Spotify->refresh();
}

int Spotify::getExpires() {
    if(o2Spotify)
        return o2Spotify->expires();
    return -1;
}

void Spotify::onOpenBrowser(const QUrl &url) {
    qDebug() << "Opening browser with URL" << url.toString();
    //QDesktopServices::openUrl(url);
    emit openBrowser(url);
}

void Spotify::onCloseBrowser() {
    // don't know how to close the broser tab/window and switch to ourselves
    qDebug() << "Spotify::onCloseBrowser()";
    emit closeBrowser();
}

void Spotify::onRefreshFinished(QNetworkReply::NetworkError error, QString errorString) {
    //QNetworkReply *tokenReply = qobject_cast<QNetworkReply *>(sender());
    //qDebug() << "Spotify::onRefreshFinished(): " << error << ", " << tokenReply->errorString();
    qDebug() << "Spotify::onRefreshFinished(): " << error;
    emit refreshFinished(error, errorString);
}

void Spotify::onLinkedChanged() {
    qDebug() << "Linked changed!";
    emit linkedChanged();
}

void Spotify::onLinkingSucceeded() {
    O2Spotify *o2s = qobject_cast<O2Spotify *>(sender());
    if (!o2s->linked()) {
        return;
    }
    QVariantMap extraTokens = o2s->extraTokens();
    if (!extraTokens.isEmpty()) {
        emit extraTokensReady(extraTokens);
        qDebug() << "Extra tokens in response:";
        foreach (QString key, extraTokens.keys()) {
            qDebug() << "\t" << key << ":" << (extraTokens.value(key).toString().left(3) + "...");
        }
    }
    emit linkingSucceeded();
}

void Spotify::onLinkingFailed() {
    qDebug() << "Linking failed!";
    emit linkingFailed();
}

bool Spotify::isLinked() {
    return o2Spotify->linked();
}

// --- Personal Spotify application -------------------------------------------
// Spotify limits the application registered for Hutspot to a handful of
// accounts. Anyone else registers an application of their own on
// developer.spotify.com and gives its client ID here. Such an application
// has no secret in Robstify: its login is protected by PKCE.

const char PERSONAL_CLIENT_ID_KEY[] = "spotify_personal/client_id";

QString Spotify::personalClientId() {
    return QSettings().value(PERSONAL_CLIENT_ID_KEY).toString();
}

void Spotify::applyClientId() {
    QString personal = personalClientId();
    if (personal.isEmpty()) {
        o2Spotify->setClientId(O2_CONSUMER_KEY);
        o2Spotify->setClientSecret(O2_CONSUMER_SECRET);
    } else {
        o2Spotify->setClientId(personal);
        o2Spotify->setClientSecret(QString());
    }
}

// Returns false when the value does not look like a client ID (32 letters
// and digits). The sessions are stored per client ID: going back to an
// earlier one finds its session again.
bool Spotify::setPersonalClientId(const QString &value) {
    QString candidate = value.trimmed();
    if (!candidate.isEmpty() && !QRegExp("[0-9A-Za-z]{32}").exactMatch(candidate))
        return false;
    if (candidate == personalClientId())
        return true;
    QSettings settings;
    if (candidate.isEmpty())
        settings.remove(PERSONAL_CLIENT_ID_KEY);
    else
        settings.setValue(PERSONAL_CLIENT_ID_KEY, candidate);
    settings.sync();
    applyClientId();
    emit linkedChanged();
    return true;
}
