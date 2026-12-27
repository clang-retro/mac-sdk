# mac-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Mac OS](https://clang-retro.github.io/assets/brand/badges/macos.svg)](https://clang-retro.github.io/mac-sdk/)

The classic Mac OS SDK lets you make applications for System 0.1 to
Mac OS 9, on 68k and PowerPC, with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). It has the
Toolbox headers, C and C++ libraries, and tools that make applications.
It also makes Carbon applications that operate on Mac OS 9 and on
Mac OS X. You can redistribute all of its files.

Completeness: 96% ([how we measure it](docs/completeness.md))

Carbon completeness: 100% ([how we measure it](docs/carbon-completeness.md))

## Get started

- [Install the compiler and the SDK](docs/install.md). One command
  installs them on Linux. A Docker image is also available.
- [Build applications](docs/building.md).
- [Build the sysroot yourself](docs/sysroot.md).

## Documentation

- [Carbon applications](docs/carbon.md)
- [The Toolbox headers](docs/headers.md)
- [Which System has which call](docs/availability.md)
- [Tests](docs/tests.md)
- [Not done yet](docs/status.md)
- [Documentation site](https://clang-retro.github.io/mac-sdk/)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project. Some parts have other licenses. Refer to [LICENSE](LICENSE) and
[docs/license.md](docs/license.md).
