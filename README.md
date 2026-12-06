# KeepMyMic

A tiny background tool that stops AirPods (and other Bluetooth headsets) from taking over your Mac's microphone, so their sound quality stays crisp.

<div align="center">

[![Homebrew tap](https://img.shields.io/badge/Homebrew-zard--studios%2Ftap-blue)](https://github.com/Zard-Studios/homebrew-tap)
[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
![Size](https://img.shields.io/badge/binary-~34%20KB-orange)

</div>

## 🚀 Quick Setup

```sh
brew install zard-studios/tap/keepmymic
keepmymic setup
```

## 🌍 Setup & Documentation / Configurazione

Select your language / Seleziona la tua lingua:

- [English 🇬🇧 (Setup Guide)](Tutorial/README.en.md)
- [Italiano 🇮🇹 (Guida all'installazione)](Tutorial/README.it.md)
- [Español 🇪🇸 (Guía de instalación)](Tutorial/README.es.md)
- [Français 🇫🇷 (Guide d'installation)](Tutorial/README.fr.md)

## ✨ Highlights

- One C file, no dependencies, no UI, no network, no polling.
- Sleeps until macOS changes the default input, then acts instantly.
- Remembers your last non-Bluetooth mic (built-in, USB, audio interface) and puts it back.
- Zero configuration: pick another mic by hand and it learns it.
- Your AirPods keep working as output.
- `keepmymic doctor` and `keepmymic logs` for quick diagnostics.
- `keepmymic update` upgrades only KeepMyMic and restarts it.

## 🤝 Credits

Created by Zard Studios.

Copyright (c) 2026 Zard Studios. Released under the MIT License.
