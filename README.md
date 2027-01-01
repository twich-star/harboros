# HarborOS

HarborOS is a small, open-source Unix-like hobby operating system project.  
It aims to grow into a simple, readable, and hackable system with a clean kernel foundation and familiar Unix ideas.

> A safe harbor for learning, building, and experimenting with operating systems.

## Goals

- **Unix-like design** — simple interfaces, clear abstractions, and familiar concepts.
- **Small and readable** — a codebase that is easy to understand and modify.
- **Open source** — built in the open, welcoming contributions.
- **Hobby-friendly** — a practical foundation for learning kernel and OS development.

## Current Status

HarborOS is in an early bootstrap stage. The repository currently includes:

- a Multiboot-compatible boot entry (for GRUB)
- a minimal 32-bit kernel entry point
- a basic VGA text console
- an initial build setup for cross-compilation

## Project Layout

```text
boot/           Boot assembly (Multiboot header + entry)
kernel/         Kernel core
include/kernel/ Public kernel headers
docs/           Design notes and roadmap
linker.ld       Kernel linker script
Makefile        Build rules
```

## Build (cross-compiler)

You will need a cross toolchain (for example `i686-elf-gcc` and `i686-elf-binutils`).

```sh
make
```

This produces:

```text
build/harboros.kernel
```

## Run with QEMU (optional)

If you have QEMU installed:

```sh
make run
```

## Roadmap

See [docs/roadmap.md](docs/roadmap.md) for the next steps.

## Contributing

Contributions are welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) before opening a pull request.

## Contributors

- [@twich-star](https://github.com/twich-star) (nactivecorp) — creator & maintainer

## License

HarborOS is licensed under the BSD 2-Clause License. See [LICENSE](LICENSE).
