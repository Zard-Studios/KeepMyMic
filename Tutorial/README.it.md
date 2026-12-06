# KeepMyMic: Guida all'installazione 🇮🇹

## Perché

Quando le AirPods diventano il microfono del Mac, macOS le passa al profilo chiamata e la qualità audio crolla. KeepMyMic rimette il tuo vero microfono.

## Installazione

```sh
brew install zard-studios/tap/keepmymic
brew services start keepmymic
```

Parte al login e consuma pochissime risorse.

## Come funziona

1. Colleghi le AirPods; macOS le seleziona come ingresso.
2. KeepMyMic nota il cambio e ripristina l'ultimo ingresso non Bluetooth che usavi.
3. Se non ne ha ancora imparato uno, usa il microfono integrato.

Se scegli un altro microfono non Bluetooth in Impostazioni di Sistema, diventa il nuovo preferito.

## Usare il microfono delle AirPods di proposito

```sh
brew services stop keepmymic
```

Riavvialo con `brew services start keepmymic`.

## Disinstallazione

```sh
brew services stop keepmymic
brew uninstall keepmymic
```

## Problemi

Se Homebrew dice che il tap non è attendibile, esegui `brew trust zard-studios/tap` e riprova.
