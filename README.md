# C++ Vector and Unique Pointer

A C++20 capstone project implementing a resizable vector and an exclusive-ownership smart pointer. The project explores how these types manage memory, object lifetimes, and ownership transfers.

**Status:** Complete. Both test suites pass with AddressSanitizer and UndefinedBehaviorSanitizer enabled.

## Implementations

- [`CustomVector<T>`](custom_vector.hpp) manages raw storage and tracks size and capacity. It supports indexed access, iterators, `reserve`, `push_back`, `emplace_back`, copying, and moving.
- [`UniquePtr<T>`](unique_ptr.hpp) owns a single object and deletes it when the owner goes out of scope. It transfers ownership through moves and provides `get`, `reset`, and `release`.

## Build and test

Use Make, CMake 3.20 or newer, and a C++20 compiler with AddressSanitizer and UndefinedBehaviorSanitizer support. From the project root, run `make test` to configure the build, compile both test executables, and run them with CTest. Both sanitizers are enabled by default.

| Command | What it runs |
| --- | --- |
| `make test` | Both suites through CTest, with output on failure |
| `make run_vector` | [`custom_vector_tests.cpp`](custom_vector_tests.cpp) directly |
| `make run_pointer` | [`unique_ptr_tests.cpp`](unique_ptr_tests.cpp) directly |

The vector suite covers growth, bounds checking, iteration, move-only elements, and cleanup when construction throws. The pointer suite checks ownership transfer, release, and destruction during move assignment.

### AddressSanitizer startup hang on macOS

If tests built with Xcode 26.2 hang on startup on macOS Tahoe, use Homebrew Clang 22. On an Apple Silicon Mac with `llvm@22` installed at the default Homebrew location, run the following to select it for this build.

```sh
cmake -S . -B build -DCMAKE_CXX_COMPILER=/opt/homebrew/opt/llvm@22/bin/clang++
make test
```

CMake remembers the compiler in `build/`. Run the configure command again after `make clean`. See the [LLVM issue](https://github.com/llvm/llvm-project/issues/200447) for details on the startup hang.
