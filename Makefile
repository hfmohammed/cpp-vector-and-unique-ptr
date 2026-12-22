.PHONY: configure build_vector build_pointer build_all run_vector run_pointer run_all test clean

configure:
	cmake -S . -B build

build_vector: configure
	cmake --build build --target vector_tests

build_pointer: configure
	cmake --build build --target ptr_tests

build_all: configure
	cmake --build build

run_vector: build_vector
	./build/vector_tests

run_pointer: build_pointer
	./build/ptr_tests

run_all: run_vector run_pointer

test: build_all
	ctest --test-dir build --output-on-failure

clean:
	rm -rf build
