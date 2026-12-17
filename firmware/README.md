# Firmware

| Folder | Firmware | Status |
|---|---|---|
| [`qmk/`](qmk/) | QMK + VIA (C) | **Main firmware**: remappable keys, OLED modes, idle animation |
| [`kmk/`](kmk/) | KMK (CircuitPython) | Earlier firmware, kept for reference |

## QMK + VIA

```
qmk/
├── pokemon_hackpad_via.uf2        prebuilt firmware, ready to flash
├── via.json                       VIA definition (load it in VIA's Design tab)
└── keyboards/pokemon_hackpad/     goes in qmk_firmware/keyboards/
    ├── keyboard.json              matrix pins, encoder, USB IDs, features
    ├── config.h                   I²C/OLED setup, VIA layer and macro counts
    └── keymaps/via/
        ├── keymap.c               layers, custom keycodes, encoder logic, OLED UI
        ├── anim_frames.h          204-frame idle animation (128×32 bitmaps)
        └── rules.mk               VIA, encoder map, keycode strings
```

### Features

- **5 layers**, all remappable in VIA. Layers 3 and 4 ship blank. There are 16 VIA macros, and the knob can be remapped on every layer.
- **Live OLED keymap:** the display reads the current keymap from memory, so remapping a key in VIA updates the screen right away.
- **Three OLED modes**, switched with encoder + Key 1:
  1. Keybinds only.
  2. Keybinds, then the Pokemon animation after 10 s idle.
  3. Keybinds, then a status screen (layer, Caps Lock), then the animation.
- **Encoder button:** tap to go to the next layer; hold for 3 s to jump to the RP2040 bootloader.
- **Custom keycodes** (shown under VIA's *Custom* tab):

  | Keycode | Description |
  |---|---|
  | `SCRN_PASTE` | Print Screen → Enter → Alt+Tab → wait 1.5 s → Ctrl+V → Enter. The wait doesn't block the keyboard. |
  | `OLED_MODE` | Cycle the OLED mode |
  | `ENC_CYCLE` | Next layer; hold for 3 s to enter the bootloader |

### Build from source

Requires a working [QMK setup](https://docs.qmk.fm/newbs_getting_started) (tested on QMK 0.34.8).

```sh
cp -r keyboards/pokemon_hackpad ~/qmk_firmware/keyboards/
cd ~/qmk_firmware
make pokemon_hackpad:via
```

### Flash

1. Hold the encoder button for 3 s, or double-tap reset on the XIAO. The `RPI-RP2` drive appears.
2. Copy `pokemon_hackpad_via.uf2` onto the drive. The board reboots by itself.
3. Open [VIA](https://usevia.app), turn on **Settings → Show Design tab**, and load `via.json`.

## KMK

See [`kmk/README.md`](kmk/README.md).
