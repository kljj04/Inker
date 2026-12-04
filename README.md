[![Architecture](https://img.shields.io/badge/Architecture-x86__64-24292f?style=flat-square)](https://github.com/kljj04/Inker)
[![Language](https://img.shields.io/badge/Language-C%2FINK-3465a4?style=flat-square)](https://github.com/kljj04/Inker)
[![Stage](https://img.shields.io/badge/Stage-Frontend-555555?style=flat-square)](https://github.com/kljj04/Inker)
[![Parser](https://img.shields.io/badge/Parser-Recursive_Descent-24292f?style=flat-square)](https://github.com/kljj04/Inker)
[![Build](https://img.shields.io/badge/Build-Make-555555?style=flat-square)](https://github.com/kljj04/Inker)

# Inker

Inker is an experimental compiler frontend for the INK programming language. The project currently focuses on lexical analysis, recursive-descent parsing, AST ownership, diagnostics and AST inspection.

The compiler is written in C and follows the project’s PascalCase naming, Allman braces and explicit `VOID` conventions. INK source uses permission-qualified declarations and is designed around explicit types, controlled mutability and a low-level programming model.

## Project overview

- C23-oriented compiler frontend
- INK lexer with typed keywords, literals, permissions and operators
- Recursive-descent parser for declarations, expressions and control flow
- AST nodes for functions, variables, conditionals, loops, calls, assignments and indexing
- Source-position diagnostics with code snippets
- AST dumper for parser development and syntax validation
- Separate `Inkerd` target reserved for language-service or daemon integration

The current `inker` binary validates an INK source file and prints its AST. It does not yet generate machine code or execute the input program. Runtime facilities such as arrays, strings, matrix storage, function evaluation and built-in functions remain future implementation stages.

## Getting started

Build the compiler from the project root:

```bash
make -f Makefiles/Makefile Inker
```

Inspect the example source:

```bash
Build/Binaries/inker test.ink
```

The command succeeds when the source is lexically and syntactically valid, then writes the AST to standard output. Parser errors include the source path, line, column, highlighted source line and diagnostic message.

## Language snapshot

Variable and function declarations use permission-qualified types:

```ink
set [rw-d] UINTN Add ([r---] UINTN A, [r---] UINTN B) {
    return A + B;
}
```

The loop form is:

```ink
for (Index, Limit, Step) {
    Body;
}
```

Index access follows C postfix syntax, including chained access:

```ink
Value = Matrix[I];
Value = Matrix[I][J];
```

These forms are currently represented in the AST. Their runtime semantics are not implemented yet.

## Permission bits

INK declarations use a fixed four-character permission token:

```text
[rwxd]
 ||||
 |||└─ d: delete or lifetime-management permission
 ||└── x: execute permission
 |└─── w: write permission
 └──── r: read permission
```

Every position accepts its letter or `-`. For example, `[rw-d]` means read, write and delete are present while execute is absent; `[r---]` is read-only. The lexer validates the shape and stores the token as `TOKEN_PERMISSION`. Semantic enforcement is not implemented yet.

Permission tokens are required before types in declarations and before types in function parameters:

```ink
set [rw-d] UINTN Value = 0;
set [r---] STRING Name;
set [rw-d] UINTN Compare ([r---] STRING A, [r---] STRING B) {
    return 0;
}
```

## Repository layout

| Path | Role |
| --- | --- |
| `Common/` | Shared C types and definitions |
| `Inker/Include/` | Frontend headers and AST interfaces |
| `Inker/Source/Lexer/` | Source tokenization |
| `Inker/Source/Parser/` | Syntax parsing |
| `Inker/Source/AST/` | AST ownership and dumping |
| `Inker/Source/Diagnostics/` | Source diagnostics |
| `Inkerd/` | Daemon or language-service target |
| `Makefiles/` | Build configuration |
| `Scripts/` | Build and runner scripts |
| `Docs/` | English and Korean project documentation |

## Documentation

[한국어 문서](Docs/ko_KR/README.md) · [English documentation](Docs/en_US/README.md)

The [documentation index](Docs/README.md) links to architecture, language and build documentation. It distinguishes parser support from features that still require a runtime or code generator.

## Development status

The frontend is under active development. Syntax additions should be reflected in the lexer, parser, AST ownership, AST dump output, examples and both language documentation sets. A parser feature is considered syntax-complete when `inker test.ink` builds and emits the corresponding AST without diagnostics.
