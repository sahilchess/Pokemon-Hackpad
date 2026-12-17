# KMK Firmware (earlier version)

The first firmware for the hackpad, written in CircuitPython with [KMK](https://github.com/KMKfw/kmk_firmware). The [QMK firmware](../qmk/) has since replaced it, and it's kept here for reference.

| File | Description |
|---|---|
| `main.py` | Standard keymap: copy, paste, mute / redo, Ctrl+Shift+A, undo. The knob controls volume, the RGB LEDs swirl, and the OLED shows a static title. |
| `main_input_remapper.py` | Variant where every key sends an unused F13–F20 key, so the keys can be remapped on the computer with [Input Remapper](https://github.com/sezanzeb/input-remapper). |

## Keymap (`main.py`)

```
Copy     Paste        Mute (encoder push)
Redo     Ctrl+Shift+A Undo
```

## Setup

1. Install CircuitPython on the XIAO RP2040.
2. Copy the `kmk` folder from [kmk_firmware](https://github.com/KMKfw/kmk_firmware) onto the `CIRCUITPY` drive.
3. Copy `main.py` onto `CIRCUITPY`. It runs automatically on boot.
