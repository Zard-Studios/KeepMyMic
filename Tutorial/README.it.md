# KeepMyMic: Guida all'installazione 🇮🇹

## Perché

Quando le AirPods diventano il microfono del Mac, macOS le passa al profilo chiamata e la qualità audio crolla. KeepMyMic rimette il tuo vero microfono.

## Installazione

```sh
brew install zard-studios/tap/keepmymic
keepmymic setup
```

Parte al login e consuma pochissime risorse.

## Come funziona

1. Colleghi le AirPods; macOS le seleziona come ingresso.
2. KeepMyMic nota il cambio e ripristina l'ultimo ingresso non Bluetooth che usavi.
3. Se non ne ha ancora imparato uno, usa il microfono integrato.

Se scegli un altro microfono non Bluetooth in Impostazioni di Sistema, diventa il nuovo preferito.

## Usare il microfono delle AirPods di proposito

```sh
keepmymic stop
```

Riavvialo con `keepmymic setup`.

## Disinstallazione

```sh
keepmymic stop
brew uninstall keepmymic
```

## Aggiornamento

```sh
keepmymic update
```

Aggiorna solo KeepMyMic (nessun altro pacchetto Homebrew) e riavvia il servizio se era attivo.

## Diagnostica

```sh
keepmymic doctor
keepmymic logs --follow
```

`keepmymic doctor` controlla che il servizio sia attivo, mostra l'ingresso predefinito, tutti i microfoni con il loro tipo (integrato, USB, Bluetooth...) e il log recente. Incolla l'output in una issue se qualcosa non va. `keepmymic logs` mostra ogni volta che KeepMyMic ha ripristinato il microfono.

## Problemi

Se Homebrew dice che il tap non è attendibile, esegui `brew trust zard-studios/tap` e riprova.
