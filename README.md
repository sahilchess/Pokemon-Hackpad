# Pokemon Hackpad

A custom 5-key macropad with a rotary encoder and an OLED display, designed end to end: schematic and PCB in KiCad, a 3D-printed case in Onshape, and custom QMK firmware for the RP2040.

[![View PCB on KiCanvas](https://hack.club/pcb-badge)](https://kicanvas.org/?repo=https%3A%2F%2Fgithub.com%2Fsahilchess%2FPokemon-Hackpad%2Ftree%2Fmain%2Fhardware%2Fpcb)
&nbsp;<img alt="Hackatime" src="https://hackatime.hackclub.com/api/v1/badge/U05D9BJD4UC/project/Pokemon-Hackpad,Pokemon%20Hackpad,Pokemon%20Hackpad%20Phantom">
&nbsp;[Onshape CAD](https://cad.onshape.com/documents/8d1a80880a531cce319d6767/w/a72820820093b362710dff01/e/ab70c80eedf68ce27917fcfd)
&nbsp;·&nbsp;[Project site](https://sahilchess.github.io/Pokemon-Hackpad/)
&nbsp;·&nbsp;[Demo video](https://user-cdn.hackclub-assets.com/01a20631-ce0f-7694-acb6-e5bbcc95c691/hackpad.mp4)

<p align="center">
  <img src="assets/hackpad_build.jpeg" alt="Assembled Pokemon Hackpad" width="420">
</p>

Built through [Hackpad](https://hackpad.hackclub.com), a Hack Club program for designing and manufacturing your own macropad.

**Tools:** KiCad · Onshape · QMK (C) · KMK (CircuitPython) · Python

---

## Highlights

- **Custom PCB:** a 2×3 diode matrix (5 MX switches + encoder push button), with a XIAO RP2040, an EC11 encoder, a 128×32 I²C OLED and three SK6812 MINI-E footprints. Fabricated by JLCPCB.
- **3D-printed case:** a three-part body (top, middle, bottom) plus a two-part knob, printed in three colours and held together with M3 heat-set inserts.
- **QMK + VIA firmware:**
  - Keys and encoder are remappable live in [VIA](https://usevia.app), with 5 layers and 16 macros.
  - The OLED reads the live keymap from memory and shows what each key does on the current layer.
  - Three OLED display modes, including a 204-frame Pokemon animation when the pad is idle.
  - Hold the encoder to enter the bootloader, so reflashing needs no reset button.
- **Iterated design:** v1 was printed, assembled and critiqued, and the problems were fixed in v2 (see [Design process](#design-process)).

## Repository layout

```
.
├── hardware/
│   ├── pcb/            KiCad 10 project (schematic, layout, project libraries, 3D models)
│   ├── case/
│   │   ├── assembly.step   full case assembly
│   │   ├── step/           individual parts (top, middle, bottom, knob)
│   │   └── stl/            print-ready files, named by part and filament colour
│   └── artwork/        DXF artwork used on the case (Meowth, Pokemon logo, plate)
├── production/
│   ├── gerbers.zip     PCB fabrication files
│   └── jlcpcb/         BOM, pick-and-place, designators, IPC netlist
├── firmware/
│   ├── qmk/            QMK + VIA firmware (main): source, prebuilt .uf2, VIA definition
│   └── kmk/            earlier CircuitPython/KMK firmware
├── docs/
│   ├── BOM.md          bill of materials
│   └── costs.csv       project funding / costs
├── assets/             photos, 3D model for the web viewer, demo video
├── JOURNAL.md          build log
└── index.html          project site (GitHub Pages)
```

## Hardware

| | |
|---|---|
| **MCU** | Seeed XIAO RP2040 |
| **Keys** | 5× Cherry MX-style switches, DSA keycaps |
| **Encoder** | EC11 rotary encoder with push button (wired into the key matrix) |
| **Display** | 0.91" 128×32 SSD1306 OLED over I²C (400 kHz) |
| **LEDs** | 3× SK6812 MINI-E (on PCB; not working in the current build) |
| **Matrix** | 2 rows × 3 columns, COL2ROW, 6× 1N4148 diodes |
| **Case** | 3D printed, 4× M3×16 screws, 4× M3 heat-set inserts |

<details>
<summary><b>Pinout</b></summary>

| Function | Pin |
|---|---|
| Rows 0 / 1 | GP3 / GP4 |
| Columns 0 / 1 / 2 | GP26 / GP27 / GP28 |
| Encoder A / B | GP2 / GP1 |
| Encoder push | matrix row 0, col 2 |
| OLED SDA / SCL | GP6 / GP7 |
| RGB data | GP29 |

</details>

### PCB

<img width="1250" alt="PCB render" src="https://github.com/user-attachments/assets/e868651f-b0b2-4760-a1d3-5f7368389428" />
<img width="1250" alt="PCB layout" src="https://github.com/user-attachments/assets/b562254a-c9d8-4f44-96f8-50fde488c712" />

### Case

<img width="1250" alt="Case render" src="https://github.com/user-attachments/assets/b6be5433-32b3-4005-9e4a-8cd28a8db402" />
<img width="1250" alt="Case render" src="https://github.com/user-attachments/assets/79f80972-4f14-406a-a01a-ce2361633350" />
<img width="1250" alt="Case render" src="https://github.com/user-attachments/assets/909ae86d-40e8-42d0-9a8a-7262f05f65ff" />

## Firmware

The main firmware is **QMK with VIA**. Full details are in [`firmware/README.md`](firmware/README.md).

| Layer | Key 1 | Key 2 | Key 3 | Key 4 | Key 5 | Knob |
|---|---|---|---|---|---|---|
| 0 · Base | Screenshot → paste | Save | Copy | Paste | Undo | Volume |
| 1 · Media | Play/Pause | Mute | Previous | Next | Stop | Seek |
| 2 · Nav | Super | Reopen tab | Close tab | New tab | Terminal | Switch tab |
| 3–4 | *blank, for user mapping in VIA* | | | | | |

**Encoder controls:** tap to go to the next layer · hold for 3 s to enter the bootloader · encoder + Key 1 to cycle the OLED mode.

**OLED modes:**
1. Keybinds only.
2. Keybinds, then the animation when idle.
3. Keybinds, then a status screen (layer, Caps Lock), then the animation.

<details>
<summary><b>Flashing</b></summary>

1. Hold the encoder button for 3 s, or double-tap reset on the XIAO. A drive called `RPI-RP2` appears.
2. Copy [`firmware/qmk/pokemon_hackpad_via.uf2`](firmware/qmk/pokemon_hackpad_via.uf2) onto it.
3. In VIA, turn on **Settings → Show Design tab**, then load [`firmware/qmk/via.json`](firmware/qmk/via.json).

</details>

## Design process

After printing and assembling v1, I listed everything wrong with it and fixed each item in a redesign:

- The PCB had no clearance for the switches.
- The OLED fit was too tight, and the diodes and MCU had no clearance.
- The USB plug didn't fit its opening.
- The screw holes were too long and the body was too thick.
- The slanted profile added nothing.
- The Meowth artwork didn't print cleanly.

While redesigning, I moved the case to an Onshape assembly so the parts could be checked against each other for fit.

The trickiest bug was a **non-manifold body error** in Onshape during a boolean subtract. I traced it to overlapping, zero-length segments in the imported DXF artwork and fixed it by cleaning the file with a Python script using `ezdxf`.

On the PCB side, the OLED pin order was reversed in the first revision, so I fixed it and ordered the board again.

The full step-by-step log is in [`JOURNAL.md`](JOURNAL.md).

## Bill of materials

| Qty | Part |
|---|---|
| 1 | Seeed XIAO RP2040 |
| 5 | Cherry MX-style switches |
| 5 | DSA keycaps (1U) |
| 1 | EC11 rotary encoder |
| 1 | 0.91" 128×32 SSD1306 OLED |
| 6 | 1N4148 DO-35 diodes |
| 3 | SK6812 MINI-E RGB LEDs |
| 4 | M3×16 mm screws |
| 4 | M3×5×4 mm heat-set inserts |

More detail, including the kit contents and PCB order, is in [`docs/BOM.md`](docs/BOM.md).

<p>
  <img height="40" alt="KiCad" src="assets/icons/kicad_icon.png" />
  <img height="40" alt="Onshape" src="assets/icons/onshape_icon.png" />
</p>
