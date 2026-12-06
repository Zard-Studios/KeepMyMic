# KeepMyMic : Guide d'installation 🇫🇷

## Pourquoi

Quand les AirPods deviennent le micro du Mac, macOS les bascule en profil appel et la qualité audio s'effondre. KeepMyMic remet votre vrai micro.

## Installation

```sh
brew install zard-studios/tap/keepmymic
brew services start keepmymic
```

Il démarre à l'ouverture de session et consomme très peu de ressources.

## Fonctionnement

1. Vous connectez les AirPods ; macOS les sélectionne comme entrée.
2. KeepMyMic détecte le changement et rétablit la dernière entrée non Bluetooth utilisée.
3. S'il n'en a pas encore appris, il utilise le micro intégré.

Si vous choisissez un autre micro non Bluetooth dans Réglages Système, il devient le nouveau préféré.

## Utiliser volontairement le micro des AirPods

```sh
brew services stop keepmymic
```

Relancez-le avec `brew services start keepmymic`.

## Désinstallation

```sh
brew services stop keepmymic
brew uninstall keepmymic
```

## Dépannage

Si Homebrew indique que le tap n'est pas approuvé, exécutez `brew trust zard-studios/tap` puis réessayez.
