# Build and validate

[한국어 버전](../ko_KR/Build.md) · [Documentation index](README.md)

Build the compiler from the project root:

```sh
make -f Makefiles/Makefile Inker
```

Inspect an input AST with:

```sh
Build/Binaries/inker test.ink
```

The current command validates and dumps the AST; it does not execute the program. `test.ink` contains a Levenshtein-shaped example. Its string and matrix calls are runtime boundaries, not built-in implementations yet.
