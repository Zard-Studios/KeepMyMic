# KeepMyMic : Guide d'installation 🇫🇷

## Pourquoi

Quand les AirPods deviennent le micro du Mac, macOS les bascule en profil appel et la qualité audio s'effondre. KeepMyMic remet votre vrai micro.

## Installation

```sh
brew install zard-studios/tap/keepmymic
keepmymic setup
```

Il démarre à l'ouverture de session et consomme très peu de ressources.

## Fonctionnement

1. Vous connectez les AirPods ; macOS les sélectionne comme entrée.
2. KeepMyMic détecte le changement et rétablit la dernière entrée non Bluetooth utilisée.
3. S'il n'en a pas encore appris, il utilise le micro intégré.

Si vous choisissez un autre micro non Bluetooth dans Réglages Système, il devient le nouveau préféré.

## Utiliser volontairement le micro des AirPods

```sh
keepmymic stop
```

Relancez-le avec `keepmymic setup`.

## Désinstallation

```sh
keepmymic stop
brew uninstall keepmymic
```

## Mise à jour

```sh
keepmymic update
```

Met à jour uniquement KeepMyMic (aucun autre paquet Homebrew) et redémarre le service s'il était actif.

## Diagnostic

```sh
keepmymic doctor
keepmymic logs --follow
```

`keepmymic doctor` vérifie que le service tourne, affiche l'entrée par défaut, tous les micros avec leur type (intégré, USB, Bluetooth...) et le journal récent. Collez sa sortie dans une issue en cas de problème. `keepmymic logs` montre chaque fois que KeepMyMic a rétabli votre micro.

## Dépannage

Si Homebrew indique que le tap n'est pas approuvé, exécutez `brew trust zard-studios/tap` puis réessayez.
