.PHONY: build run

build:
	@cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug > /dev/null 2>&1
	@cmake --build build -- -j$(nproc) 2>&1 | grep -E "error:|warning:" || true

run: build
	@./build/app $(ARGS)