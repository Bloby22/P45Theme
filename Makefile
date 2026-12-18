.PHONY: all build test preview clean
all: build
build:
	cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
	cmake --build build -j
test: build
	cd build && ctest --output-on-failure
preview: build
	./build/p45theme build dist/P45Theme --variant dark --force
	./build/p45theme validate dist/P45Theme
clean:
	rm -rf build dist
