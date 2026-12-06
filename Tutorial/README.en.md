# KeepMyMic: Setup Guide 🇬🇧

## Why

When AirPods become the Mac's microphone, macOS switches them to the call profile and the audio quality collapses. KeepMyMic puts your real microphone back.

## Install

```sh
brew install zard-studios/tap/keepmymic
keepmymic setup
```

It starts at login and uses almost no resources.

## How it works

1. You connect your AirPods; macOS selects them as the input.
2. KeepMyMic sees the change and restores the last non-Bluetooth input you used.
3. If it has not learned one yet, it uses the built-in microphone.

Choose a different non-Bluetooth mic in System Settings and it becomes the new preferred one.

## Use the AirPods microphone on purpose

```sh
keepmymic stop
```

Start it again with `keepmymic setup`.

## Uninstall

```sh
keepmymic stop
brew uninstall keepmymic
```

## Update

```sh
keepmymic update
```

Upgrades only KeepMyMic (no other Homebrew packages) and restarts the service if it was running.

## Diagnostics

```sh
keepmymic doctor
keepmymic logs --follow
```

`keepmymic doctor` checks that the service is running, shows the default input, every input device with its type (built-in, USB, Bluetooth...) and the recent log. Paste its output in an issue if something goes wrong. `keepmymic logs` shows each time KeepMyMic restored your microphone.

## Troubleshooting

If Homebrew says the tap is untrusted, run `brew trust zard-studios/tap` and retry.
