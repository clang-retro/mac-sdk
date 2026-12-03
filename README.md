# mac-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Mac OS](https://clang-retro.github.io/assets/brand/badges/macos.svg)](https://clang-retro.github.io/mac-sdk/)

Completeness: 81% ([how we measure](docs/completeness.md))

The classic Mac OS SDK lets you make applications for System 0.1 to
Mac OS 9, on 68k and PowerPC, with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). It has Toolbox
headers in the Universal Interfaces style, C and C++ libraries, and
tools that make applications. You can redistribute all of its files.

## Quick start

Get the sysroot from the nightly release of clang-retro/dos-sdk
(`get-toolchain.sh -s macos-classic`), or build it with
`build-sysroot.sh`. Then compile a file:

```sh
clang --target=m68k-apple-macos     -O2 -Iinclude -c hello.c   # 68k
clang --target=powerpc-apple-macos9 -O2 -Iinclude -c hello.c   # PowerPC
```

## Documentation

- [The sysroot](docs/sysroot.md)
- [Building applications](docs/building.md)
- [The Toolbox headers](docs/headers.md)
- [Which System has which call](docs/availability.md)
- [Tests](docs/tests.md)
- [Completeness](docs/completeness.md)
- [Not done yet](docs/status.md)
- [Documentation site](https://clang-retro.github.io/mac-sdk/)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project.
Some parts have other licenses. Refer to [LICENSE](LICENSE) and
[docs/license.md](docs/license.md).
