# P45Theme task recipes. Run `just` to list them.

default:
    @just --list

# Configure and build in Release mode
build:
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build -j

# Build and run the test suite
test: build
    cd build && ctest --output-on-failure

# Build and validate the dark and light theme bundles
preview: build
    ./build/p45theme build dist/P45Theme --variant dark --force
    ./build/p45theme validate dist/P45Theme
    ./build/p45theme build dist/P45ThemeLight --variant light --force
    ./build/p45theme validate dist/P45ThemeLight

# Format the C and C++ sources
fmt:
    clang-format -i include/p45theme/*.h include/p45theme/**/*.hpp src/**/*.cpp tests/*.cpp

# Check formatting without changing files
fmt-check:
    clang-format --dry-run --Werror include/p45theme/*.h include/p45theme/**/*.hpp src/**/*.cpp tests/*.cpp

# Remove build and dist output
clean:
    rm -rf build build-debug dist
