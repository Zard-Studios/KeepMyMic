# KeepMyMic: Setup Guide 🇬🇧

## Why

When AirPods become the Mac's microphone, macOS switches them to the call profile and the audio quality collapses. KeepMyMic puts your real microphone back.

## Install

```sh
brew install zard-studios/tap/keepmymic
brew services start keepmymic
```

It starts at login and uses almost no resources.

## How it works

1. You connect your AirPods; macOS selects them as the input.
2. KeepMyMic sees the change and restores the last non-Bluetooth input you used.
3. If it has not learned one yet, it uses the built-in microphone.

Choose a different non-Bluetooth mic in System Settings and it becomes the new preferred one.

## Use the AirPods microphone on purpose

```sh
brew services stop keepmymic
```

Start it again with `brew services start keepmymic`.

## Uninstall

```sh
brew services stop keepmymic
brew uninstall keepmymic
```

## Troubleshooting

If Homebrew says the tap is untrusted, run `brew trust zard-studios/tap` and retry.
