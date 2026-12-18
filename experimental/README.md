# Experimental languages

The core of P45Theme is C/C++ (C++20). This folder is the experimental
corner and intentionally contains **only two languages**:

| Language | Folder | What it does |
| --- | --- | --- |
| Odin | `odin/` | Prints the P45Theme palette as CSS variables |
| V | `v/` | Prints the P45Theme palette as CSS variables |

Both examples mirror the palette from `src/theme/palette.cpp` so the theme
can be experimented with outside the C++ builder. They are not required to
build P45Theme and are not part of CI yet.

## Run

```sh
odin run experimental/odin
v run experimental/v/main.v
```

> Status: experimental. The Odin and V toolchains were not available in the
> development environment where this was written, so these examples are
> source-reviewed but not compiler-verified yet.
