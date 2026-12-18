# Theme format

`p45theme build <dir>` writes a theme bundle:

```text
theme.json        manifest: id, name, version, target, variant, file list
palette.json      colour palette
palette.css       the same palette as CSS custom properties
layout.json       1920x1080 layout metrics (margin, card size, row position)
wallpaper.bmp     1920x1080 wallpaper
preview.bmp       1280x720 home-screen preview
icons/*.bmp       512x512 category icons (8)
README.txt        bundle notes
checksums.sha256  SHA-256 of every other file in the bundle
```

`theme.json` contains `"signed": false`: the bundle is unsigned original
artwork, not a retail-installable signed PS4 theme.
