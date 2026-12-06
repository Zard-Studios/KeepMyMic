# KeepMyMic: Guía de instalación 🇪🇸

## Por qué

Cuando los AirPods pasan a ser el micrófono del Mac, macOS los cambia al perfil de llamada y la calidad del audio se hunde. KeepMyMic vuelve a poner tu micrófono real.

## Instalación

```sh
brew install zard-studios/tap/keepmymic
keepmymic setup
```

Arranca al iniciar sesión y consume muy pocos recursos.

## Cómo funciona

1. Conectas los AirPods; macOS los selecciona como entrada.
2. KeepMyMic detecta el cambio y restaura la última entrada no Bluetooth que usabas.
3. Si aún no ha aprendido ninguna, usa el micrófono integrado.

Si eliges otro micrófono no Bluetooth en Ajustes del Sistema, pasa a ser el nuevo preferido.

## Usar el micrófono de los AirPods a propósito

```sh
keepmymic stop
```

Vuelve a activarlo con `keepmymic setup`.

## Desinstalación

```sh
keepmymic stop
brew uninstall keepmymic
```

## Actualización

```sh
keepmymic update
```

Actualiza solo KeepMyMic (ningún otro paquete de Homebrew) y reinicia el servicio si estaba activo.

## Diagnóstico

```sh
keepmymic doctor
keepmymic logs --follow
```

`keepmymic doctor` comprueba que el servicio esté activo, muestra la entrada predeterminada, todos los micrófonos con su tipo (integrado, USB, Bluetooth...) y el registro reciente. Pega su salida en una issue si algo falla. `keepmymic logs` muestra cada vez que KeepMyMic restauró tu micrófono.

## Problemas

Si Homebrew dice que el tap no es de confianza, ejecuta `brew trust zard-studios/tap` y reintenta.
