# KeepMyMic

A tiny background tool that stops AirPods (and other Bluetooth headsets) from taking over your Mac's microphone.

When a Bluetooth headset becomes the input device, macOS switches it to the call profile and output quality collapses. `keepmymic` sleeps until the default input changes. If the new input is Bluetooth, it puts back the last non-Bluetooth input you used (built-in mic, USB mic, audio interface...). Your AirPods keep working as output.

- One C file, no dependencies, no polling, no UI, no network.
- Nothing to configure: pick another non-Bluetooth mic by hand and it learns it.
- If nothing was remembered yet, it falls back to the built-in microphone.

## Install

```sh
brew tap zard-studios/tap
brew install keepmymic
brew services start keepmymic
```

Or from source: `make && make install`.

## Limits

If you really want the AirPods microphone, stop the service (`brew services stop keepmymic`).

## License

MIT, Zard Studios.
