# Bloom

Bloom is an experimental game engine created for learning purposes.
It is a place to explore engine architecture, C++, graphics, and the tools used to build interactive software.

The project is a work in progress. APIs, structure, and features may change at any time.

## Building

Bloom uses CMake 3.25 or newer and requires a C++20-capable compiler.

```sh
cmake -S . -B build
cmake --build build
```

To build without the test target:

```sh
cmake -S . -B build -DBUILD_TESTS=OFF
cmake --build build
```

## Tests

Tests are enabled by default and use the GoogleTest copy in `externals/googletest`.

```sh
cmake --build build --target run_tests
```

For multi-configuration generators such as Visual Studio, specify a configuration when needed:

```sh
cmake --build build --config Debug --target run_tests
```

## License

Bloom is licensed under the MIT License. See [LICENSE](LICENSE) for details.