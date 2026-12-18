package main

import "core:fmt"

// P45Theme palette (dark variant), mirrored from src/theme/palette.cpp.
// Experimental: prints the palette as CSS custom properties.
Color :: struct {
	name: string,
	hex:  string,
}

PALETTE := [?]Color{
	{"background-top", "#0d111c"},
	{"background-bottom", "#04060c"},
	{"surface", "#1c2234"},
	{"surface-focused", "#f5f7fc"},
	{"text", "#f5f7fc"},
	{"text-muted", "#a6b0c4"},
	{"accent", "#0070d1"},
	{"accent-secondary", "#54a9ff"},
	{"focus-ring", "#ffffff"},
}

main :: proc() {
	fmt.println(":root {")
	for color in PALETTE {
		fmt.printf("  --p45-%s: %s;\n", color.name, color.hex)
	}
	fmt.println("}")
}
