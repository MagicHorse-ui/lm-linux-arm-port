# Luigi's Mansion

A native port of Luigi's Mansion for Linux AArch64 handhelds. The package holds no game code:
the first launch translates the game's code from your own disc with gekko-recomp and
keeps the result in `luigismansion/cache`.

## Installation

Copy your disc image of Luigi's Mansion (USA, GLME01, revision 0) into `luigismansion/gamefiles`.
Accepted: `.iso`, `.gcm`, and `.rvz` as Dolphin saves it by default (Zstandard) or
uncompressed. RVZ images compressed with bzip2 or LZMA need converting again with
Dolphin's defaults, or to ISO.

Memory card A is kept in `luigismansion/saves/USA/Card A` as Dolphin GCI files.
Copy them to or from Dolphin's `GC/USA/Card A` folder to move saves between the two.
A card from an earlier version (`saves/memcard-a.raw`) is imported on first launch
and kept as `memcard-a.raw.imported`.

## Controls

Buttons are named by position, since handhelds print different labels on them.

| Handheld | GameCube |
|--|--|
| Bottom face button | A |
| Left face button | B |
| Right face button | X |
| Top face button | Y |
| L1, L2 | L |
| R2 | R |
| R1 | Z |
| Start | Start |
| D-Pad | D-Pad |
| Left stick | Control stick |
| Right stick | C stick |

PortMaster's exit chord (usually Select + Start) quits and saves the memory card.

The settings menu (Guide) has a Game tab:

- **Right stick up**: aim the Poltergust down as on the GameCube, or up. This also turns the view
  of the Game Boy Horror's look-around mode the same way, on both sticks.
- **Flashlight button**: hold B to keep the flashlight off as on the GameCube, or press B to
  switch it off and on.

The game's own options offer a Sidestep control style, where the left stick moves Luigi without
turning him.

## Notes

- Requires OpenGL ES 3.1 and glibc 2.27 or newer.
- `luigismansion/log.txt` holds the log of the last run.
- On a handheld with two screens, such as the Anbernic RG DS, the second screen shows the
  Game Boy Horror map of Luigi's floor: cleared rooms are lit, and Luigi's room is marked.
  Tap the arrows on it to look at another floor; after 5 seconds it returns to Luigi's floor.

## Thanks

- Function list: [Yasiki](https://github.com/Moddimation/Yasiki), the Luigi's Mansion decompilation (CC0).
- Translation: [gekko-recomp](https://github.com/Producdevity/gekko-recomp) (GPL-3.0). Rendering: [Starlet](https://github.com/Producdevity/starlet) (GPL-3.0). RVZ decompression: zstd (BSD).

This is an unofficial fan project, not affiliated with Nintendo.
