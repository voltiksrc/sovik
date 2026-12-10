# sovik

SOVIK - Software Operations and Versioned Installation Kit

A lightweight package manager for Sector 19, written in C17 with simplicity and maintainability in mind.

## Status

Sovik is in early development and is not ready for production use.

## Dependencies

### Build
- GNU Make
- LLVM
- Clang
- LLD
- libfetch (development headers)

### Runtime
- libc
- libfetch

### Testing
- Python 3

## Building

Entire project:

```sh
make
```

Just the library:

```sh
make lib
```

Just the cli:

```sh
make cli
```

## Source layout

```text
cli/       Command-line interface
lib/       Core library
include/   Public headers
man/       Manual pages
tests/     Test files
```

## License

Licensed under [BSD-2-Clause](LICENSE).
