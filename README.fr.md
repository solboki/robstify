*[English](README.md) | Français*

# Robstify

Robstify est une télécommande Spotify pour Sailfish OS. Elle parcourt votre bibliothèque, pilote un appareil Spotify Connect (en pratique Spotify Soloist, qui tourne sur le téléphone lui-même) et fournit la bibliothèque, la file de lecture et les paroles à l'écran de la voiture grâce à [Sailplay](https://github.com/0312birdzhang/harbour-sailplay).

Robstify est né comme un fork de [Hutspot](https://github.com/sailfish-spotify/hutspot), de Willem-Jan de Hoog et ses contributeurs, adapté à l'API de Spotify de 2026. Depuis la version 2.0.0, c'est un projet à part entière, avec son nom et son paquet. Hutspot reste l'origine de l'essentiel du code ; il est crédité dans l'application et plus bas.

Le montage repose sur deux pièces :

- **Spotify Soloist**, le lecteur officiel de Spotify pour Linux, joue la musique sur le téléphone et apparaît comme un appareil Spotify Connect.
- **Robstify** sert de télécommande et fait le lien avec l'écran de la voiture.

Librespot n'est pas utilisé : Spotify refuse depuis 2025-2026 les clés de déchiffrement aux comptes récents (erreur `audio key 0 1`), et aucun contournement n'existe.

## Avant d'essayer

- Il faut un compte **Spotify Premium** (Soloist et l'API de lecture l'exigent).
- **Soloist n'est pas fourni.** C'est un logiciel propriétaire, à télécharger chez Spotify. Chaque version cesse de fonctionner 90 jours après sa compilation.
- **L'identifiant d'application Spotify intégré à Robstify est celui hérité de Hutspot. Il appartient à l'auteur d'origine de Hutspot et il est limité à cinq utilisateurs.** Une personne hors de cette liste ne peut pas se connecter avec lui. Depuis la 2.2.0, Réglages → « Application Spotify » accepte l'identifiant client de votre propre application : créez-en une sur le [tableau de bord développeur de Spotify](https://developer.spotify.com/dashboard) (Web API, adresse de redirection `http://127.0.0.1:8888/`, barre finale comprise), copiez son identifiant client (jamais le secret), saisissez-le et choisissez « Enregistrer et se connecter ». C'est Spotify qui décide qui peut créer une telle application.
- Tout a été construit et essayé sur un seul appareil : un Jolla Phone (aarch64) sous Sailfish OS 5. Le paquet armv7hl est construit mais n'a pas été essayé.

## Contenu du dépôt

| Chemin | Contenu |
|---|---|
| `src/`, `qml/`, `robstify.pro` | L'application : partie C++ (session Spotify, réseau, découverte) et interface |
| `python/`, `dbus/` | Le service de la voiture pour Sailplay et les fichiers d'activation D-Bus |
| `scripts/` | Scripts Soloist utilisés par la page Réglages (clé, appairage, état) |
| `translations/`, `tools/` | Traductions de l'interface (46 langues) et le script qui les entretient |
| `rpm/`, `.github/workflows/` | Description du paquet, et le workflow qui construit les RPM et publie les Releases |
| `tools/soloist-audiores/` | Programme d'accompagnement : lanceur de Soloist, correction du rôle audio, fichier de service systemd |
| `tools/soloist-netwatch/` | Programme d'accompagnement : relance de Soloist après un changement de réseau |

L'historique du dépôt conserve tout l'historique de Hutspot, ainsi que les versions livrées avant la 2.0.0.

## Installation complète sur un téléphone neuf

### 1. Créer une clé Soloist et télécharger Soloist

1. Connectez-vous à Spotify for Developers (developer.spotify.com) avec le compte Premium.
2. Créez une **clé d'API Soloist**, en suivant la documentation Soloist du site. La clé commence par `spak_`. Gardez-la pour l'étape 4.
3. Téléchargez `soloist_release_arm64.tar.gz` depuis la page « Downloads and updates » de la documentation Soloist, et copiez-le sur le téléphone.

Puis, dans un terminal sur le téléphone :

```
devel-su pkcon install libatomic
mkdir -p ~/soloist && tar -xzf soloist_release_arm64.tar.gz -C ~/soloist
```

Si Spotify cesse un jour de jouer, retéléchargez d'abord Soloist (limite de 90 jours).

### 2. Installer Robstify

[![Add to Harpoon](add-to-harpoon.png)](https://github.com/JuhaniLehtimaeki/Harpoon)

Avec [Harpoon](https://github.com/JuhaniLehtimaeki/Harpoon), scannez ce code (ou ajoutez `https://github.com/solboki/robstify`) pour installer le paquet et suivre ses mises à jour.

Ou téléchargez `robstify-2.2.0-1.aarch64.rpm` depuis la page [Releases](https://github.com/solboki/robstify/releases), copiez-le sur le téléphone, puis dans un terminal :

```
devel-su pkcon install-local robstify-2.2.0-1.aarch64.rpm
```

Le paquet contient l'application, ses traductions, le service « Parcourir » de l'écran de la voiture avec ses fichiers d'activation D-Bus, et les scripts Soloist utilisés par la page Réglages (`/usr/share/robstify/scripts/`). Le bac à sable SailJail est désactivé, sinon la connexion serait redemandée à chaque lancement.

**Vous venez du fork de Hutspot de ce dépôt (versions jusqu'à la 0.16.0) ?** À son premier lancement, Robstify reprend la session Spotify et les réglages de Hutspot : rien n'est à ressaisir. Les fichiers de Hutspot ne sont pas modifiés. Une fois que Robstify fonctionne, désinstallez Hutspot (`devel-su pkcon remove hutspot`) : sinon les deux applications partageraient une seule session Spotify, utiliseraient le même port local pour la connexion et apparaîtraient côte à côte sur l'écran de la voiture.

### 3. Installer le lanceur et la correction du volume (`soloist-audiores`)

Sans lui, les boutons de volume règlent la sonnerie au lieu de la musique, et Soloist joue par-dessus les autres lecteurs.

- Le lanceur `soloist-audiores` suit l'état de lecture de Soloist par son interface locale (option `--ws`). Il réserve la ressource « lecture audio » auprès du gestionnaire de ressources de Sailfish dès que la musique démarre, la rend à la pause, et met Soloist en pause quand une autre application (ou un appel) prend la ressource.
- La bibliothèque `libforcerole` remplace le rôle `music` du flux audio de Soloist par `x-maemo`, le seul auquel s'applique le volume des boutons.

```
devel-su pkcon install git gcc libresource-devel glib2-devel
git clone https://github.com/solboki/robstify.git
cd robstify/tools/soloist-audiores
sh install.sh
systemctl --user enable soloist
```

L'installation se termine en affichant l'état du service `soloist`. S'il n'est pas `active` à ce stade, continuez : la clé n'est enregistrée qu'à l'étape suivante. Le journal du lanceur est `~/.cache/soloist-audiores.log`.

### 4. Saisir la clé Soloist dans Robstify

1. Ouvrez Robstify, puis **Réglages**, section **Lecteur du téléphone (Soloist)**.
2. Collez la clé dans **Nouvelle clé Soloist** et touchez **Enregistrer la clé**. Robstify la range dans `~/.config/soloist/env` (lisible par l'utilisateur seul) et redémarre Soloist.
3. La ligne d'état indique ensuite soit que Soloist est connecté au compte Spotify, soit qu'il n'est pas appairé et qu'il faut utiliser « Réappairer ».

La même opération est possible au terminal ; la clé est demandée sans être affichée :

```
/usr/share/robstify/scripts/soloist-setkey.sh
```

### 5. Appairer le téléphone au compte Spotify

1. Dans la même section des Réglages, touchez **Réappairer**.
2. Dans les trois minutes, ouvrez une application Spotify sur un autre appareil (ordinateur, autre téléphone) **sur le même Wi-Fi** et choisissez l'appareil « JollaPhone ».
3. Robstify confirme que l'appairage est fait et que Soloist est connecté.

Équivalent au terminal : `/usr/share/robstify/scripts/soloist-pair.sh`. Pour vérifier la session : `~/soloist/soloist ctl status` indique `logged in: yes`.

Changer ou révoquer la clé annule la session : il faut alors appairer de nouveau.

Enfin, connectez-vous au compte Spotify dans Robstify lui-même (avec votre propre identifiant client si vous n'êtes pas sur la liste de l'application intégrée, voir plus haut) et choisissez « JollaPhone » dans sa page Appareils.

### 6. Relance automatique après un changement de réseau (`soloist-netwatch`)

Soloist ne rétablit pas lui-même sa connexion aux serveurs de Spotify quand le téléphone change de réseau (Wi-Fi vers données mobiles, autre Wi-Fi) ou perd internet quelques secondes : il disparaît alors de la liste des appareils. Le service `soloist-netwatch` surveille le réseau et relance Soloist une fois la connexion stable. Il le relance aussi quand Soloist perd sa session, et le laisse tranquille quand il attend un appairage.

```
cd robstify/tools/soloist-netwatch
sh install.sh
```

Le journal des relances se trouve dans `~/.cache/soloist-netwatch.log`. Les délais se règlent dans `~/.config/soloist/netwatch.conf` (modèle : `netwatch.conf.example`).

## Intégration à Sailplay (écran de la voiture)

Cette section s'adresse au développeur de Sailplay et à toute personne qui adapte une autre application musicale.

### Ce que fait Robstify

- **Lecture sur l'écran de la voiture.** Robstify expose un lecteur MPRIS (`qml/components/PlaybackState.qml`) : titre, pochette, barre de progression, déplacement, précédent / lecture-pause / suivant.
- **Page « Parcourir ».** Un service séparé, `python/sailplay_service.py`, répond aux requêtes `content.browse` de Sailplay à l'aide du SDK Sailplay de `/opt/sailplay`. Sans Sailplay, le service ne démarre pas et Robstify fonctionne comme avant.

### Déclaration

Le fichier `.desktop` déclare :

```
Categories=AudioVideo;Audio;Player;
X-Sailplay-ApiVersion=1
X-Sailplay-Service=org.solboki.Robstify
X-Sailplay-ObjectPath=/org/sailplay/v1/App
X-Sailplay-Presentation=template
X-Sailplay-Capabilities=content;queue;
X-Sailplay-BackgroundService=org.solboki.robstify
```

Deux fichiers d'activation D-Bus sont installés dans `/usr/share/dbus-1/services/` :

| Nom sur le bus | Programme lancé | Rôle |
|---|---|---|
| `org.solboki.Robstify` | `python3 /usr/share/robstify/python/sailplay_service.py` | Service de contenu pour Sailplay ; s'arrête après dix secondes d'inactivité |
| `org.solboki.robstify` | `/usr/bin/robstify` (instance unique) | L'application elle-même, démarrée depuis la voiture au besoin |

### La page « Parcourir »

Elle utilise la composition « musique » des indications de présentation proposées dans la [demande de fusion n° 9 de harbour-sailplay](https://github.com/0312birdzhang/harbour-sailplay/pull/9) :

```
racine        tabs=true, side="queue"   Playlists, Albums, Podcasts, Livres audio, Récents
  Albums      cartes avec pochette      un album par carte
    <album>   liste                     la première ligne lit l'album entier ;
                                        un morceau s'ajoute à la file de lecture
  queue       panneau de droite         file de lecture, morceau en cours marqué « playing »,
                                        options Aléatoire et Répéter
```

Avec un Sailplay qui ne connaît pas ces indications (l'officiel aujourd'hui), le service le détecte à l'import et les mêmes pages s'affichent en listes simples.

Après chaque action qui modifie la file ou une option, le service augmente la `version` de la page racine et la republie, pour que Sailplay relise le panneau de droite.

### D'où viennent les données, et où reste le jeton

- Les onglets et les cartes viennent d'un résumé de la bibliothèque que Robstify conserve dans sa base LocalStorage (clé `car_library`). Ils s'affichent tout de suite, même sans réseau.
- Les morceaux, la file et les options sont demandés au Robstify en cours d'exécution par D-Bus : méthode `request(id, method, path, body)` et signal `reply(id, status, body)` de l'interface `org.solboki.RobstifyApp`, objet `/app`, nom `org.solboki.robstify` (`qml/components/DBusControl.qml`).
- Robstify seul détient la session Spotify et la renouvelle. **Le service de la voiture ne voit jamais de jeton.**
- Robstify n'accepte qu'une liste fermée de requêtes (`carRoutes` dans `DBusControl.qml`) : morceaux d'un album, éléments d'une playlist, épisodes d'un podcast, lecture de l'état du lecteur et de la file, ajout d'un morceau ou d'un épisode à la file, suivant, aléatoire, répétition. Tout le reste est refusé.

### État des essais

Utilisée en voiture le 25 novembre 2026 (Fiat Scudo 2024, CarPlay sans fil) avec une version d'essai de Sailplay qui comprend les indications de présentation : onglets, cartes, ajout de morceaux à la file, Aléatoire et Répéter ont tous fonctionné.

Le service peut aussi être essayé sans voiture ni compte Spotify : une application factice qui répond sous un autre nom de bus, un faux serveur HTTP Spotify, et le service lancé avec les variables d'environnement `ROBSTIFY_APP_SERVICE` et `ROBSTIFY_CAR_SERVICE` réglées sur des noms d'essai, l'hôte étant simulé avec `sailplay_sdk.content.ContentClient`.

## Versions

### Robstify

| Version | Contenu |
|---|---|
| 2.0.0 | Première version sous le nom Robstify, comme projet à part entière. Un seul paquet RPM (application, service de la voiture, fichiers D-Bus, scripts Soloist) construit par GitHub Actions et publié dans les Releases, installable avec Harpoon. Nouveaux noms partout : programme `robstify`, réglages sous `/robstify/`, noms D-Bus `org.solboki.robstify` et `org.solboki.Robstify`. La session et les réglages du fork de Hutspot sont repris au premier lancement. Mêmes fonctions que le fork 0.16.0 |
| 2.1.0 | Interface et textes de l'écran de la voiture en 46 langues. Le français, ainsi que les textes anciens de l'allemand, du finnois, de l'italien, du suédois et du chinois traditionnel, viennent de traducteurs humains ; tout le reste est de la traduction automatique non relue : les corrections sont bienvenues dans `translations/*.ts` (voir `tools/translations.py`) |
| 2.1.1 | Écran de la voiture : les pages Albums, Playlists, Podcasts, Livres audio et Récents de Parcourir étaient vides depuis la 2.1.0. |
| 2.2.0 | Réglages : connexion avec votre propre application Spotify (identifiant client, connexion PKCE sans secret), pour les comptes que l'application intégrée n'accepte pas. |

### Avant la 2.0.0 : le fork de Hutspot

Ces versions étaient livrées sous forme de fichiers à copier par-dessus le paquet Hutspot de Chum. Elles restent dans l'historique du dépôt.

| Version | Contenu |
|---|---|
| 0.5.1 | Adaptation à l'API Spotify de février 2026 |
| 0.6.0 | Interface en français, menu déroulant Sailfish, mini-lecteur |
| 0.7.0 | Page « À la une », tri des albums (titre, artiste, genre, date) |
| 0.8.0 | Podcasts et livres audio, cache de la liste des albums |
| 0.9.0 | Ajout à la bibliothèque (étoile, appui long), toucher un titre le lit |
| 0.9.1 | Pochette sur l'écran de verrouillage (Amber MPRIS), notifications Sailfish |
| 0.9.2 | Reprise de la lecture quand la session Spotify a disparu (relance de Soloist) |
| 0.9.3 | JollaPhone reste dans la liste des appareils en données mobiles |
| 0.10.0 | Écran de la voiture (Sailplay) : barre de progression et déplacement, bouton « Parcourir », démarrage depuis la voiture ; boutons des écouteurs |
| 0.11.0 | Réglages : état de Soloist, « Réappairer », nouvelle clé ; scripts `soloist-pair.sh` et `soloist-setkey.sh` |
| 0.12.0 | Partie compilée corrigée : les requêtes réseau refonctionnent après un passage Wi-Fi / données mobiles (défaut de Qt 5) ; compilation sur le téléphone avec `build-hutspot-binary.sh` |
| 0.12.1 | Reprise plus rapide après un changement de réseau : Qt oublie les connexions de l'ancien réseau, les requêtes sans réponse depuis 12 s sont annulées, l'état de lecture est revérifié toutes les 2 s tant que Spotify est injoignable ; plus d'erreur 403 au premier appui quand l'état affiché était périmé ; le script de compilation installe avec zypper |
| 0.13.0 | Connexion au compte robuste face aux changements de réseau : une panne réseau pendant le renouvellement du jeton n'efface plus la session (seul un refus explicite de Spotify le fait) ; renouvellement en arrière-plan avec nouvelles tentatives silencieuses ; une requête refusée pour jeton expiré attend le nouveau jeton puis repart ; plus de dialogue « Connexion réseau perdue. Quitter ? » ni de page de connexion ouverte toute seule ; bannières d'erreur réseau limitées à une par minute ; réglage « Gérer la connexion réseau » supprimé |
| 0.14.0 | Page « Parcourir » de la voiture (indications de présentation Sailplay) : onglets Albums, Playlists, Podcasts, Livres audio, Récents ; cartes avec pochette ; morceaux d'un album ou d'une playlist, dont l'appui ajoute à la file ; panneau de droite avec la file de lecture, Aléatoire et Répéter. Les morceaux et la file sont demandés à Hutspot par D-Bus (liste fermée de requêtes), le service ne voit aucun jeton. Partie compilée inchangée (0.13.0). Repli en listes simples avec le Sailplay officiel |
| 0.15.0 | Écran de la voiture (Sailplay 0.1.1-158 et suivants) : le bouton de mode du lecteur règle lecture normale, répétition du morceau, répétition de la liste et aléatoire (MPRIS `LoopStatus` et `Shuffle`) ; paroles synchronisées, demandées à lrclib.net si le réglage « Paroles sur l'écran de la voiture » est activé (désactivé par défaut) |
| 0.16.0 | Écran de la voiture : la file de lecture de Spotify est fournie au bouton « File » du lecteur de Sailplay (capacité `queue`, actions `queue.read` et `queue.play`) ; il faut un Sailplay qui connaît cette capacité, sans effet avec les autres |

### soloist-audiores

| Version | Contenu |
|---|---|
| 1.2.0 | Lanceur, rôle audio `x-maemo`, interception du chargement de PulseAudio |
| 2.0.0 | Relais avec les autres lecteurs (Audiobook, SailCast) : Soloist met en pause l'application qui jouait, et se met en pause quand une autre prend la main |
| 2.1.0 | Surveillance de PulseAudio : Soloist se met en pause quand un autre lecteur démarre, même si Sailfish ne signale pas la perte de la ressource ; journal dans `~/.cache/soloist-audiores.log` |

### soloist-netwatch

| Version | Contenu |
|---|---|
| 1.0.0 | Relance de Soloist après un changement de réseau ou une coupure d'internet |
| 1.0.1 | Test d'internet sans la commande `timeout`, absente de Sailfish OS |
| 1.1.0 | Ignore les commandes « soloist ctl » du lanceur |
| 1.2.0 | Ne relance plus un Soloist déconnecté de son compte (en attente d'appairage) |
| 1.3.0 | Relance aussi quand Soloist perd sa session ; relance au plus tard 45 s après un changement de réseau même si le test d'internet échoue ; test d'internet sur plusieurs serveurs |

## Limites connues

- **Données mobiles.** La découverte locale (mDNS) y est impossible : Spotify ne liste alors plus JollaPhone parmi les appareils, bien qu'il accepte toujours les commandes envoyées à son identifiant. Robstify rajoute lui-même dans la liste l'appareil choisi en dernier. Si cet appareil est un autre que le téléphone, il reste affiché même éteint.
- **Parties fermées de l'API Spotify.** Spotify a fermé aux applications en mode développeur les nouveautés éditoriales, les catégories, les recommandations, la radio et le contenu des playlists dont on n'est pas propriétaire. La page « À la une » est reconstruite à partir de ce qui reste ouvert.
- **Langues.** L'anglais britannique est la langue source. Seul le français est entièrement écrit par un humain ; les 45 autres langues sont pour l'essentiel des traductions automatiques que personne n'a relues.
- **Identifiant d'application.** Celui qui est intégré à Robstify est hérité de Hutspot et appartient à l'auteur d'origine de Hutspot, limité à cinq utilisateurs. Les autres ont besoin de leur propre application Spotify (Réglages → « Application Spotify », depuis la 2.2.0) ; cette connexion utilise PKCE et n'a pas encore été essayée sur un vrai compte.

## Licences et crédits

Robstify est sous licence MIT ; voir `LICENSE`.

Il est dérivé de [Hutspot](https://github.com/sailfish-spotify/hutspot) : Copyright (C) 2018-2019 Willem-Jan de Hoog, Copyright (C) 2019 contributeurs de sailfish-spotify (Maciej Janiszewski, rgrnetalk, Mark Washeim et d'autres), sous la même licence. La page À propos de l'application cite les contributeurs, les traducteurs et les bibliothèques sur lesquelles Hutspot est bâti (O2, qmdnsengine, spotify-web-api-js).

Soloist est un logiciel propriétaire de Spotify et n'est pas fourni. Le SDK Sailplay utilisé par le service de la voiture est fourni par Sailplay (GPL-3.0-or-later) et n'est pas copié ici. Robstify n'est pas affilié à Spotify.
