*English | [Français](README.fr.md)*

# Robstify

Robstify is a Spotify remote control for Sailfish OS. It browses your library, drives a Spotify Connect device (in practice Spotify Soloist running on the phone itself), and serves the library, the play queue and the lyrics to a car screen through [Sailplay](https://github.com/0312birdzhang/harbour-sailplay).

Robstify started as a fork of [Hutspot](https://github.com/sailfish-spotify/hutspot), by Willem-Jan de Hoog and contributors, adapted to the 2026 Spotify API. Since version 2.0.0 it is a project of its own, with its own name and its own package. Hutspot remains the origin of most of the code and is credited in the application and below.

Two pieces do the work:

- **Spotify Soloist**, the official Spotify player for Linux, plays the music on the phone and shows up as a Spotify Connect device.
- **Robstify** is the remote control and the link to the car screen.

Librespot is not used: since 2025-2026 Spotify refuses decryption keys to recent accounts (error `audio key 0 1`), and there is no workaround.

## Before you try it

- A **Spotify Premium** account is required (Soloist and the playback API need it).
- **Soloist is not included.** It is proprietary and must be downloaded from Spotify. Each build stops working 90 days after it was compiled.
- **The Spotify application ID built into Robstify is the one inherited from Hutspot. It belongs to Hutspot's original author and is limited to five users.** Someone outside that list cannot log in with it. Since 2.2.0, Settings → "Spotify application" takes the client ID of an application of your own: create one on the [Spotify developer dashboard](https://developer.spotify.com/dashboard) (Web API, redirect address `http://127.0.0.1:8888/`, final slash included), copy its client ID (never the secret), enter it and choose "Save and sign in". Spotify decides who may create such an application.
- Everything was built and tested on one device: a Jolla Phone (aarch64) with Sailfish OS 5. The armv7hl package is built but untested.

## What is in this repository

| Path | Content |
|---|---|
| `src/`, `qml/`, `robstify.pro` | The application: C++ part (Spotify session, network, discovery) and interface |
| `python/`, `dbus/` | The car service for Sailplay and the D-Bus activation files |
| `scripts/` | Soloist helpers used by the Settings page (key, pairing, state) |
| `translations/`, `tools/` | Interface translations (46 languages) and the script that maintains them |
| `rpm/`, `.github/workflows/` | Package description, and the workflow that builds the RPMs and publishes the Releases |
| `tools/soloist-audiores/` | Companion program: Soloist launcher, audio-role fix, systemd service file |
| `tools/soloist-netwatch/` | Companion program: restarts Soloist after a network change |

The history of the repository keeps the whole history of Hutspot, and the versions delivered before 2.0.0.

## Full installation on a fresh phone

### 1. Create a Soloist key and download Soloist

1. Sign in to Spotify for Developers (developer.spotify.com) with the Premium account.
2. Create a **Soloist API key**, following the Soloist documentation there. The key starts with `spak_`. Keep it for step 4.
3. Download `soloist_release_arm64.tar.gz` from the "Downloads and updates" page of the Soloist documentation and copy it to the phone.

Then, in a terminal on the phone:

```
devel-su pkcon install libatomic
mkdir -p ~/soloist && tar -xzf soloist_release_arm64.tar.gz -C ~/soloist
```

If Spotify stops playing one day, download Soloist again first (90-day limit).

### 2. Install Robstify

[![Add to Harpoon](add-to-harpoon.png)](https://github.com/JuhaniLehtimaeki/Harpoon)

With [Harpoon](https://github.com/JuhaniLehtimaeki/Harpoon), scan this code (or add `https://github.com/solboki/robstify`) to install the package and follow its updates.

Or download `robstify-2.2.0-1.aarch64.rpm` from the [Releases](https://github.com/solboki/robstify/releases) page, copy it to the phone, then in a terminal:

```
devel-su pkcon install-local robstify-2.2.0-1.aarch64.rpm
```

The package contains the application, its translations, the "Browse" service for the car screen with its D-Bus activation files, and the Soloist scripts used by the Settings page (`/usr/share/robstify/scripts/`). The SailJail sandbox is disabled, otherwise the login would be asked again at every start.

**Coming from the Hutspot fork of this repository (versions up to 0.16.0)?** On its first start Robstify takes over the Spotify session and the settings of Hutspot, so nothing has to be entered again. Hutspot's own files are left untouched. Once Robstify works, remove Hutspot (`devel-su pkcon remove hutspot`): both applications would otherwise share one Spotify session, use the same local port to log in, and appear side by side on the car screen.

### 3. Install the launcher and the volume fix (`soloist-audiores`)

Without it, the volume keys set the ringtone instead of the music, and Soloist plays over other players.

- The launcher `soloist-audiores` follows Soloist's playback state through its local interface (`--ws` option). It reserves the "audio playback" resource from the Sailfish resource manager when music starts, releases it on pause, and pauses Soloist when another application (or a call) takes the resource.
- The library `libforcerole` replaces the `music` role of Soloist's audio stream with `x-maemo`, the only role the volume keys apply to.

```
devel-su pkcon install git gcc libresource-devel glib2-devel
git clone https://github.com/solboki/robstify.git
cd robstify/tools/soloist-audiores
sh install.sh
systemctl --user enable soloist
```

The installer ends by printing the state of the `soloist` service. If it is not `active` at this point, continue: the key is only saved in the next step. The launcher's log is `~/.cache/soloist-audiores.log`.

### 4. Enter the Soloist key in Robstify

1. Open Robstify, then **Settings**, section **Player on the phone (Soloist)**.
2. Paste the key in **New Soloist key** and tap **Save the key**. Robstify stores it in `~/.config/soloist/env` (readable by the user only) and restarts Soloist.
3. The status line then reads either "Connected to your Spotify account" or "Not paired: use Pair again".

The same can be done from a terminal; the key is asked without being displayed:

```
/usr/share/robstify/scripts/soloist-setkey.sh
```

### 5. Pair the phone with the Spotify account

1. In the same Settings section, tap **Pair again**.
2. Within three minutes, open a Spotify app on another device (computer, other phone) **on the same Wi-Fi** and choose the device "JollaPhone".
3. Robstify shows "Paired. Soloist is connected."

Terminal equivalent: `/usr/share/robstify/scripts/soloist-pair.sh`. To check the session: `~/soloist/soloist ctl status` shows `logged in: yes`.

Changing or revoking the key cancels the session: pair again afterwards.

Finally, log in to the Spotify account in Robstify itself (with your own client ID if you are not on the built-in application's list, see above) and choose "JollaPhone" on its Devices page.

### 6. Automatic restart after a network change (`soloist-netwatch`)

Soloist does not restore its connection to Spotify's servers when the phone changes network (Wi-Fi to mobile data, another Wi-Fi) or loses internet for a few seconds: it then disappears from the device list. The `soloist-netwatch` service watches the network and restarts Soloist once the connection is stable. It also restarts Soloist when it loses its session, and leaves it alone while it waits for pairing.

```
cd robstify/tools/soloist-netwatch
sh install.sh
```

The restart log is `~/.cache/soloist-netwatch.log`. Delays are set in `~/.config/soloist/netwatch.conf` (template: `netwatch.conf.example`).

## Sailplay integration (car screen)

This section is for the Sailplay developer and anyone adapting another music application.

### What Robstify does

- **Playback on the car screen.** Robstify exposes an MPRIS player (`qml/components/PlaybackState.qml`): title, cover, progress bar, seeking, previous / play-pause / next.
- **"Browse" page.** A separate service, `python/sailplay_service.py`, answers Sailplay's `content.browse` requests using the Sailplay SDK from `/opt/sailplay`. Without Sailplay installed the service does not start and Robstify works as before.

### Declaration

The `.desktop` file declares:

```
Categories=AudioVideo;Audio;Player;
X-Sailplay-ApiVersion=1
X-Sailplay-Service=org.solboki.Robstify
X-Sailplay-ObjectPath=/org/sailplay/v1/App
X-Sailplay-Presentation=template
X-Sailplay-Capabilities=content;queue;
X-Sailplay-BackgroundService=org.solboki.robstify
```

Two D-Bus activation files are installed in `/usr/share/dbus-1/services/`:

| Bus name | Started program | Role |
|---|---|---|
| `org.solboki.Robstify` | `python3 /usr/share/robstify/python/sailplay_service.py` | Content service for Sailplay; stops after ten idle seconds |
| `org.solboki.robstify` | `/usr/bin/robstify` (single instance) | The application itself, started from the car when needed |

### The "Browse" page

It uses the music arrangement of the presentation hints proposed in [harbour-sailplay pull request #9](https://github.com/0312birdzhang/harbour-sailplay/pull/9):

```
root          tabs=true, side="queue"   Playlists, Albums, Podcasts, Audiobooks, Recent
  Albums      cards with cover          one album per card
    <album>   list                      first row plays the whole album;
                                        a track adds itself to the play queue
  queue       side panel (right)        play queue, current track marked "playing",
                                        options Shuffle and Repeat
```

With a Sailplay that does not know the hints (the official one today), the service detects it at import time and the same pages are shown as plain lists.

After each action that changes the queue or an option, the service raises the `version` of the root page and publishes it again, so that Sailplay reloads the side panel.

### Where the data comes from, and where the token stays

- Tabs and cards come from a summary of the library that Robstify keeps in its LocalStorage database (key `car_library`). They appear at once, even without network.
- Tracks, the queue and the options are asked to the running Robstify over D-Bus: method `request(id, method, path, body)` and signal `reply(id, status, body)` on interface `org.solboki.RobstifyApp`, object `/app`, bus name `org.solboki.robstify` (`qml/components/DBusControl.qml`).
- Robstify alone holds the Spotify session and renews it. **The car service never sees a token.**
- Robstify only accepts a closed list of requests (`carRoutes` in `DBusControl.qml`): tracks of an album, items of a playlist, episodes of a show, reading the player and the queue, adding a track or episode to the queue, next, shuffle, repeat. Anything else is refused.

### Test status

Used in a car on 25 November 2026 (Fiat Scudo 2024, wireless CarPlay) with a Sailplay test build that includes the presentation hints: tabs, cards, adding tracks to the queue, Shuffle and Repeat all worked.

The service can also be exercised without a car and without a Spotify account: a stub application answering on another bus name, a fake Spotify HTTP server, and the service started with the environment variables `ROBSTIFY_APP_SERVICE` and `ROBSTIFY_CAR_SERVICE` set to test names, the host being simulated with `sailplay_sdk.content.ContentClient`.

## Versions

### Robstify

| Version | Content |
|---|---|
| 2.0.0 | First version under the name Robstify, as a project of its own. One RPM package (application, car service, D-Bus files, Soloist scripts) built by GitHub Actions and published in the Releases, installable with Harpoon. New names everywhere: program `robstify`, settings under `/robstify/`, D-Bus names `org.solboki.robstify` and `org.solboki.Robstify`. The session and the settings of the Hutspot fork are taken over on the first start. Same features as the fork 0.16.0 |
| 2.1.0 | Interface and car screen texts in 46 languages. French, and the older texts of German, Finnish, Italian, Swedish and Traditional Chinese, come from human translators; everything else is machine translation, not proofread: corrections are welcome in `translations/*.ts` (see `tools/translations.py`) |
| 2.1.1 | Car screen: the Albums, Playlists, Podcasts, Audiobooks and Recent pages of Browse were empty since 2.1.0. |
| 2.2.0 | Settings: sign in with a Spotify application of your own (client ID, PKCE login without a secret), for accounts the built-in application does not accept. |

### Before 2.0.0: the Hutspot fork

These versions were delivered as files to copy over the Hutspot package from Chum. They are kept in the history of the repository.

| Version | Content |
|---|---|
| 0.5.1 | Adaptation to the February 2026 Spotify API |
| 0.6.0 | French interface, Sailfish pulley menu, mini player |
| 0.7.0 | "Featured" page, album sorting (title, artist, genre, date) |
| 0.8.0 | Podcasts and audiobooks, cache of the album list |
| 0.9.0 | Add to library (star, long press); touching a title plays it |
| 0.9.1 | Cover on the lock screen (Amber MPRIS), Sailfish notifications |
| 0.9.2 | Playback resumes when the Spotify session has disappeared (Soloist restart) |
| 0.9.3 | JollaPhone stays in the device list on mobile data |
| 0.10.0 | Car screen (Sailplay): progress bar and seeking, "Browse" button, start from the car; headset buttons |
| 0.11.0 | Settings: Soloist state, "Pair again", new key; scripts `soloist-pair.sh` and `soloist-setkey.sh` |
| 0.12.0 | Compiled part fixed: network requests work again after switching between Wi-Fi and mobile data (Qt 5 defect); compilation on the phone with `build-hutspot-binary.sh` |
| 0.12.1 | Faster recovery after a network change: Qt forgets the connections of the old network, requests unanswered for 12 s are cancelled, playback state is rechecked every 2 s while Spotify is unreachable; no more 403 error on the first tap when the displayed state was stale; the build script installs with zypper |
| 0.13.0 | Account session robust to network changes: a network failure during token renewal no longer erases the session (only an explicit refusal from Spotify does); background renewal with silent retries; a request refused for an expired token waits for the new token and is sent again; no more "Network connection lost. Quit?" dialog or login page opening by itself; network error banners limited to one per minute; "Manage network connection" setting removed |
| 0.14.0 | Car "Browse" page (Sailplay presentation hints): tabs Albums, Playlists, Podcasts, Audiobooks, Recent; cards with cover; tracks of an album or playlist, a tap adds to the queue; right panel with the play queue, Shuffle and Repeat. Tracks and queue are requested from Hutspot over D-Bus (closed list of requests); the service sees no token. Compiled part unchanged (0.13.0). Falls back to plain lists with the official Sailplay |
| 0.15.0 | Car screen (Sailplay 0.1.1-158 and later): the mode button of the player sets normal playback, repeat track, repeat list and shuffle (MPRIS `LoopStatus` and `Shuffle`); timed lyrics, asked to lrclib.net when the setting "Lyrics on the car screen" is on (off by default) |
| 0.16.0 | Car screen: the Spotify play queue is served to the "Queue" button of the Sailplay player (capability `queue`, actions `queue.read` and `queue.play`); needs a Sailplay that knows this capability, no effect with the others |

### soloist-audiores

| Version | Content |
|---|---|
| 1.2.0 | Launcher, `x-maemo` audio role, interception of PulseAudio loading |
| 2.0.0 | Hand-over with other players (Audiobook, SailCast): Soloist pauses the application that was playing, and pauses itself when another takes over |
| 2.1.0 | PulseAudio monitoring: Soloist pauses when another player starts, even if Sailfish does not report the loss of the resource; log in `~/.cache/soloist-audiores.log` |

### soloist-netwatch

| Version | Content |
|---|---|
| 1.0.0 | Restarts Soloist after a network change or an internet outage |
| 1.0.1 | Internet test without the `timeout` command, absent from Sailfish OS |
| 1.1.0 | Ignores the launcher's `soloist ctl` commands |
| 1.2.0 | No longer restarts a Soloist that is logged out (waiting for pairing) |
| 1.3.0 | Also restarts when Soloist loses its session; restarts at the latest 45 s after a network change even if the internet test fails; internet test on several servers |

## Known limits

- **Mobile data.** Local discovery (mDNS) is impossible there: Spotify then no longer lists JollaPhone among the devices, although it still accepts commands sent to its identifier. Robstify adds the last chosen device to the list itself. If that device is not the phone, it stays listed even when switched off.
- **Closed parts of the Spotify API.** For applications in developer mode Spotify has closed editorial new releases, categories, recommendations, radio, and the content of playlists one does not own. The "Featured" page is rebuilt from what remains open.
- **Languages.** British English is the source language. Only French is fully written by a human; the 45 other languages are mostly machine translations that nobody proofread.
- **Application ID.** The one built into Robstify is inherited from Hutspot and belongs to Hutspot's original author, limited to five users. Everyone else needs a Spotify application of their own (Settings → "Spotify application", since 2.2.0); that login uses PKCE and has not been tried on a real account yet.

## Licences and credits

Robstify is under the MIT licence; see `LICENSE`.

It is derived from [Hutspot](https://github.com/sailfish-spotify/hutspot): Copyright (C) 2018-2019 Willem-Jan de Hoog, Copyright (C) 2019 sailfish-spotify contributors (Maciej Janiszewski, rgrnetalk, Mark Washeim and others), under the same licence. The About page of the application lists the contributors, the translators and the libraries Hutspot was built on (O2, qmdnsengine, spotify-web-api-js).

Soloist is proprietary Spotify software and is not included. The Sailplay SDK used by the car service is provided by Sailplay (GPL-3.0-or-later) and is not copied here. Robstify is not affiliated with Spotify.
