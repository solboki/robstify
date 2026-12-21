// Texts shown on the car screen by python/sailplay_service.py.
// This file is never loaded: it only lets lupdate put these strings in the
// translation files. tools/translations.py then writes python/car_texts.json.
import QtQuick 2.0

QtObject {
    readonly property var texts: [
        QT_TR_NOOP("Albums"),
        QT_TR_NOOP("Playlists"),
        QT_TR_NOOP("Podcasts"),
        QT_TR_NOOP("Audiobooks"),
        QT_TR_NOOP("Recent"),
        QT_TR_NOOP("Open Robstify once on the phone to load the library"),
        QT_TR_NOOP("Nothing here"),
        QT_TR_NOOP("No results"),
        QT_TR_NOOP("Queue"),
        QT_TR_NOOP("Nothing in the queue"),
        QT_TR_NOOP("Spotify cannot be reached for now"),
        QT_TR_NOOP("Spotify does not disclose the content of this playlist"),
        QT_TR_NOOP("Play the album"),
        QT_TR_NOOP("Play the playlist"),
        QT_TR_NOOP("Play all"),
        QT_TR_NOOP("Shuffle: on"),
        QT_TR_NOOP("Shuffle: off"),
        QT_TR_NOOP("Repeat: off"),
        QT_TR_NOOP("Repeat: all"),
        QT_TR_NOOP("Repeat: track")
    ]
}
