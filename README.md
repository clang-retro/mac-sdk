# mac-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Mac OS](https://clang-retro.github.io/assets/brand/badges/macos.svg)](https://clang-retro.github.io/mac-sdk/)

Completeness: 96% ([how we measure](docs/completeness.md))

Carbon completeness: 100% ([how we measure](docs/carbon-completeness.md))

The classic Mac OS SDK lets you make applications for System 0.1 to
Mac OS 9, on 68k and PowerPC, with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). It has Toolbox
headers in the Universal Interfaces style, C and C++ libraries, and
tools that make applications. It also makes Carbon applications, with
Carbon Events and Core Foundation, that run on Mac OS 9 and natively on
Mac OS X. You can redistribute all of its files.

## Quick start

Install the compiler and the classic Mac OS sysroot with one command
(Linux x86_64):

```sh
curl -fsSL https://clang-retro.github.io/install.sh | sh -s -- macos
export PATH="$HOME/.local/opt/clang-retro/bin:$PATH"
python3 ~/.local/opt/clang-retro/sysroots/macos-classic/tools/macapp.py -o Hello.bin hello.c
```

Or use the Docker image (any host that runs Docker):

```sh
docker run --rm -v "$PWD:/src" ghcr.io/clang-retro/macos python3 /opt/clang-retro/sysroots/macos-classic/tools/macapp.py -o Hello.bin hello.c
```

Refer to [Installing](docs/install.md) for all of the options, and to
[Building](docs/sysroot.md) to build the sysroot yourself.

## Documentation

- [Installing](docs/install.md)
- [The sysroot](docs/sysroot.md)
- [Building applications](docs/building.md)
- [Carbon applications](docs/carbon.md)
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
