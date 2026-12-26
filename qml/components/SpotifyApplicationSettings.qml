/**
 * Personal Spotify application: Spotify limits the application registered
 * for Hutspot to a few accounts, so anyone else enters the client ID of an
 * application of their own here.
 *
 * License: MIT
 */

import QtQuick 2.0
import Sailfish.Silica 1.0
import "../Spotify.js" as Spotify

Column {
    id: root
    width: parent.width
    spacing: Theme.paddingMedium

    readonly property string redirectAddress: "http://127.0.0.1:8888/"
    property string message: ""

    SectionHeader {
        text: qsTr("Spotify application")
    }

    Label {
        x: Theme.horizontalPageMargin
        width: parent.width - 2 * x
        wrapMode: Text.Wrap
        font.pixelSize: Theme.fontSizeSmall
        color: Theme.secondaryHighlightColor
        text: qsTr("Spotify limits the built-in application to a few accounts. If you cannot sign in, create an application of your own on developer.spotify.com with the redirect address %1, then enter its client ID here.").arg(redirectAddress)
    }

    TextField {
        id: clientId
        width: parent.width
        label: qsTr("Client ID (empty: built-in application)")
        placeholderText: label
        inputMethodHints: Qt.ImhNoAutoUppercase | Qt.ImhNoPredictiveText
        EnterKey.iconSource: "image://theme/icon-m-enter-close"
        EnterKey.onClicked: focus = false
        Component.onCompleted: text = spotify.personalClientId()
    }

    Label {
        x: Theme.horizontalPageMargin
        width: parent.width - 2 * x
        wrapMode: Text.Wrap
        font.pixelSize: Theme.fontSizeSmall
        color: Theme.highlightColor
        visible: text.length > 0
        text: root.message
    }

    Button {
        anchors.horizontalCenter: parent.horizontalCenter
        text: qsTr("Save and sign in")
        onClicked: {
            clientId.focus = false
            if(!spotify.setPersonalClientId(clientId.text)) {
                root.message = qsTr("This is not a client ID: 32 letters and digits are expected.")
                return
            }
            root.message = ""
            clientId.text = spotify.personalClientId()
            spotify.doO2Auth(Spotify._scope, app.auth_using_browser.value)
        }
    }
}
