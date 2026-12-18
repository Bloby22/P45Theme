module main

// P45Theme palette (dark variant), mirrored from src/theme/palette.cpp.
// Experimental: prints the palette as CSS custom properties.
struct Color {
	name string
	hex  string
}

const palette = [
	Color{'background-top', '#0d111c'},
	Color{'background-bottom', '#04060c'},
	Color{'surface', '#1c2234'},
	Color{'surface-focused', '#f5f7fc'},
	Color{'text', '#f5f7fc'},
	Color{'text-muted', '#a6b0c4'},
	Color{'accent', '#0070d1'},
	Color{'accent-secondary', '#54a9ff'},
	Color{'focus-ring', '#ffffff'},
]

fn main() {
	println(':root {')
	for color in palette {
		println('  --p45-${color.name}: ${color.hex};')
	}
	println('}')
}
