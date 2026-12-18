# Architecture

P45Theme is a dependency-free C++20 project.

- `include/p45theme/core/` — colour maths, a software canvas (gradients,
  waves, rounded rectangles, BMP/PPM output) and hashing (FNV-1a, CRC-32,
  SHA-256).
- `include/p45theme/theme/` — the palette, home-screen layout metrics,
  procedural icons/wallpaper/preview rendering, the `theme.json` manifest,
  the bundle builder and the bundle validator.
- `include/p45theme/util/` — small text/JSON helpers.
- `include/p45theme/p45theme.h` + `src/capi/` — the C interface.
- `src/cli/` — the `p45theme` command line interface.
- `tests/` — the test suite (kept outside `src/`).
- `experimental/` — experimental language examples. Only **Odin** and
  **V** live here; the core stays C/C++.

All artwork is generated procedurally at build time, so the repository
contains no binary image assets and no third-party artwork.
