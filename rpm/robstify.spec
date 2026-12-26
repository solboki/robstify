# Robstify: Spotify remote control for Sailfish OS, with a car screen
# integration for Sailplay. Derived from Hutspot (MIT).
#
# Built by .github/workflows/build-rpm.yml with the Sailfish SDK. On a phone
# with the build packages installed: rpmbuild -bb rpm/robstify.spec

Name:       robstify
Summary:    Spotify remote control for Sailfish OS
Version:    2.2.0
Release:    1
Group:      Applications/Multimedia
License:    MIT
URL:        https://github.com/solboki/robstify
Source0:    %{name}-%{version}.tar.bz2

Requires:   sailfishsilica-qt5 >= 0.10.9
Requires:   amber-qml-plugin-mpris
Requires:   nemo-qml-plugin-notifications-qt5
Requires:   nemo-qml-plugin-configuration-qt5
Requires:   nemo-qml-plugin-dbus-qt5
Requires:   nemo-qml-plugin-policy-qt5
Requires:   sailfish-components-media-qt5
Requires:   sailfish-components-webview-qt5
Requires:   qt5-qtdeclarative-import-localstorageplugin
Requires:   curl
Requires:   dconf

BuildRequires:  pkgconfig(sailfishapp) >= 1.0.2
BuildRequires:  pkgconfig(Qt5Core)
BuildRequires:  pkgconfig(Qt5Qml)
BuildRequires:  pkgconfig(Qt5Quick)
BuildRequires:  pkgconfig(openssl)
BuildRequires:  qt5-qttools-linguist
BuildRequires:  desktop-file-utils

%description
Robstify is a remote control for Spotify: it browses the library and drives
a Spotify Connect device, for example Spotify Soloist running on the phone.
It also serves the library, the play queue and the lyrics to the car screen
through Sailplay.

Robstify is derived from Hutspot by Willem-Jan de Hoog and contributors.
On its first start it takes over the session and the settings of Hutspot.

%prep
%setup -q -n %{name}-%{version}

%build
QMAKE=$(command -v qmake || echo /usr/lib/qt5/bin/qmake)
$QMAKE CONFIG+=release VERSION=%{version} robstify.pro
make %{?_smp_mflags}

%install
rm -rf %{buildroot}
make install INSTALL_ROOT=%{buildroot}
desktop-file-install --delete-original \
  --dir %{buildroot}%{_datadir}/applications \
   %{buildroot}%{_datadir}/applications/*.desktop

%files
%defattr(-,root,root,-)
%license LICENSE
%{_bindir}/%{name}
%{_datadir}/%{name}
%attr(755,root,root) %{_datadir}/%{name}/scripts/*.sh
%{_datadir}/applications/%{name}.desktop
%{_datadir}/icons/hicolor/*/apps/%{name}.png
%{_datadir}/dbus-1/services/org.solboki.Robstify.service
%{_datadir}/dbus-1/services/org.solboki.robstify.service

%changelog
* Sat Dec 26 2026 Boris Solodki <solboki@solodki.fr> - 2.2.0-1
- Settings: sign in with a Spotify application of your own (client ID, PKCE)

* Fri Dec 25 2026 Boris Solodki <solboki@solodki.fr> - 2.1.1-1
- Car screen: the Albums, Playlists, Podcasts, Audiobooks and Recent pages were empty since 2.1.0

* Tue Dec 22 2026 Boris Solodki <solboki@solodki.fr> - 2.1.0-1
- Interface and car screen texts in 46 languages

* Mon Dec 21 2026 Boris Solodki <solboki@solodki.fr> - 2.0.0-1
- First release under the name Robstify, as a project of its own
- Packaged as an RPM: application, car service, D-Bus files, Soloist scripts
- Takes over the Spotify session and the settings of the Hutspot fork
