<div align="center">

# P45Theme

**A PS5-inspired theme for the PS4 home screen, built in C/C++.**

[![CI](https://github.com/Bloby22/P45Theme/actions/workflows/ci.yml/badge.svg)](https://github.com/Bloby22/P45Theme/actions/workflows/ci.yml)
[![License: GPL-3.0](https://img.shields.io/badge/license-GPL--3.0--or--later-blue.svg)](LICENSE)
[![C++](https://img.shields.io/badge/C%2B%2B-20-blue.svg?logo=cplusplus)](CMakeLists.txt)
[![Version](https://img.shields.io/badge/version-0.1.0-informational.svg)](CMakeLists.txt)
[![Experimental](https://img.shields.io/badge/experimental-Odin%20%2B%20V-purple.svg)](experimental/README.md)

</div>

P45Theme generates original theme assets that give a PS4-style home screen
the clean look of the PS5 interface: a dark wave wallpaper, large rounded
game cards with a white focus ring, a minimal top bar and flat category
icons. Everything is drawn procedurally by the C++ builder — no Sony
artwork, fonts or other copyrighted assets are used.

> **Scope:** P45Theme produces unsigned, original theme assets
> (`theme.json`, wallpaper, preview and icons). A retail PS4 only installs
> themes signed by Sony, so this bundle is **not** a retail-installable
> signed theme and contains no exploit, payload, decryption keys or DRM
> circumvention. Use the wallpaper and icons as original artwork, or feed
> the bundle to a homebrew theme loader that accepts unsigned assets.

![P45Theme preview](assets/preview.png)

## Features

| Area | What it does |
| --- | --- |
| Wallpaper | 1920x1080 procedural wave wallpaper, dark and light variants |
| Preview | 1280x720 home-screen mock with top bar, game cards and focus ring |
| Icons | 8 flat 512x512 category icons: games, media, store, library, trophies, settings, profile, network |
| Palette | PS5-inspired colour palette as JSON and CSS variables |
| Layout | 1920x1080 home-screen layout metrics as JSON |
| Manifest | `theme.json` describing the whole bundle |
| Validation | Checks required files, image sizes and SHA-256 checksums |
| C API | `p45theme.h` exposes version, palette, build and validate to C callers |
| Experimental | Odin and V examples that mirror the palette (see `experimental/`) |

## Quick start

```sh
git clone https://github.com/Bloby22/P45Theme.git
cd P45Theme
make test
./build/p45theme build dist/P45Theme --variant dark
./build/p45theme validate dist/P45Theme
```

Requires a C++20 compiler and CMake 3.16+. No external dependencies.

## Commands

```text
p45theme build <out-dir> [--variant dark|light] [--force]
p45theme validate <theme-dir>
p45theme preview <out.bmp> [--variant dark|light]
p45theme wallpaper <out.bmp> [--variant dark|light]
p45theme palette [--variant dark|light] [--css]
p45theme layout
p45theme icons
p45theme version
```

## Documentation

- [Architecture](docs/ARCHITECTURE.md)
- [Theme format](docs/THEME_FORMAT.md)
- [Installing / using the assets](docs/INSTALL.md)
- [Roadmap](docs/ROADMAP.md)
- [Experimental languages (Odin and V only)](experimental/README.md)

## Disclaimer

P45Theme is an independent, unofficial project. It is not affiliated with,
endorsed by or connected to Sony Interactive Entertainment. PlayStation,
PS4 and PS5 are trademarks of their respective owners. The artwork in this
project is original and only inspired by a modern console interface. Use
the generated assets only on hardware and content you own or are authorised
to modify, keep backups, and use the software at your own risk. The
software is provided "as is", without warranty of any kind.

## License

GPL-3.0-or-later. See [LICENSE](LICENSE).
