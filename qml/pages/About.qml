/**
 * Hutspot. Copyright (C) 2018 Willem-Jan de Hoog
 *
 * License: MIT
 */

import QtQuick 2.2
import Sailfish.Silica 1.0

Page {
    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        Column {
            id: column
            width: parent.width

            PageHeader {
                title: qsTr("About")
            }

            Item {
                width: parent.width
                height: childrenRect.height

                Image {
                    id: icon

                    anchors.horizontalCenter: parent.horizontalCenter
                    asynchronous: true
                    source: app.getAppIconSource()
                }

                Column {
                    id: appTitleColumn

                    anchors {
                        left: parent.left
                        leftMargin: Theme.horizontalPageMargin
                        right: parent.right
                        rightMargin: Theme.horizontalPageMargin
                        top: icon.bottom
                        topMargin: Theme.paddingMedium
                    }

                    Label {
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: Theme.fontSizeLarge
                        text: "Robstify " + APP_VERSION
                    }

                    Label {
                        horizontalAlignment: Text.AlignHCenter
                        text: qsTr("Spotify controller for Sailfish OS")
                        width: parent.width
                        wrapMode: Text.WordWrap
                    }

                    Label {
                        horizontalAlignment: implicitWidth > width ? Text.AlignLeft : Text.AlignHCenter
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: Theme.fontSizeExtraSmall
                        text: "Copyright (C) 2026 Boris Solodki"
                        truncationMode: TruncationMode.Fade
                        width: parent.width
                    }
                    Label {
                        horizontalAlignment: implicitWidth > width ? Text.AlignLeft : Text.AlignHCenter
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: Theme.fontSizeExtraSmall
                        text: qsTr("License: MIT")
                        truncationMode: TruncationMode.Fade
                        width: parent.width
                    }
                    Label {
                        horizontalAlignment: implicitWidth > width ? Text.AlignLeft : Text.AlignHCenter
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: Theme.fontSizeExtraSmall
                        text: BUILD_DATE_TIME
                        truncationMode: TruncationMode.Fade
                        width: parent.width
                    }

                }

            }

            SectionHeader {
                text: qsTr("Based on Hutspot")
            }

            Label {
                anchors {
                    left: parent.left
                    leftMargin: Theme.horizontalPageMargin
                    right: parent.right
                    rightMargin: Theme.horizontalPageMargin
                }
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
                text: "Copyright (C) 2018-2019 Willem-Jan de Hoog\n"
                      + "Copyright (C) 2019 sailfish-spotify contributors\n"
                      + "https://github.com/sailfish-spotify/hutspot"
            }

            SectionHeader {
                text: qsTr("Contributors")
            }

            Label {
                anchors {
                    left: parent.left
                    leftMargin: Theme.horizontalPageMargin
                    right: parent.right
                    rightMargin: Theme.horizontalPageMargin
                }
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
                text:
"Willem-Jan de Hoog
Maciej Janiszewski
rgrnetalk
Mark Washeim
Boris Solodki"
            }

            SectionHeader {
                text: qsTr("Translations")
            }

            Label {
                anchors {
                    left: parent.left
                    leftMargin: Theme.horizontalPageMargin
                    right: parent.right
                    rightMargin: Theme.horizontalPageMargin
                }
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
                text:
"de: liquidsky
fr: Boris Solodki
fi: raketti
it: fravaccaro
sv: eson57
zh_Hant: dashinfantry

"
                + "The other languages, and the recent texts of the languages above, are machine translations. Corrections are welcome."
            }

            SectionHeader {
                text: qsTr("Thanks to")
            }

            Label {
                anchors {
                    left: parent.left
                    leftMargin: Theme.horizontalPageMargin
                    right: parent.right
                    rightMargin: Theme.horizontalPageMargin
                }
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
                text:
"Spotify: web api
librespot-org: Librespot
JMPerez: spotify-web-api-js
pipacs: O2
Nathan Osman: qmdnsengine
kimmoli: IconProvider & MultiItemPicker
leszek: DevicePixelRatioHack"
            }
        }

        VerticalScrollDecorator { }
    }

    onStatusChanged: {
        if(status === PageStatus.Activating)
            app.dockedPanel.setHidden()
        else if(status === PageStatus.Deactivating)
            app.dockedPanel.resetHidden()
    }
}
