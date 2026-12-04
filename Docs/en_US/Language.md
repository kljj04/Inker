# INK language

[한국어 버전](../ko_KR/Language.md) · [Documentation index](README.md)

Declarations use `set [permission] Type Name`, functions use a permission-qualified return type and parameter list, and `VOID` represents an empty parameter list.

## Permission bits

Permissions are written as an exact four-character token:

```text
[rwxd]
 ||||
 |||└─ d: delete or lifetime-management permission
 ||└── x: execute permission
 |└─── w: write permission
 └──── r: read permission
```

Each position accepts its letter or `-`.

| Position | Values | Meaning |
| --- | --- | --- |
| 1 | `r` or `-` | Read |
| 2 | `w` or `-` | Write |
| 3 | `x` or `-` | Execute |
| 4 | `d` or `-` | Delete or lifetime management |

`[rw-d]` therefore grants read, write and delete while withholding execute. `[r---]` is read-only. The lexer validates the four-character shape and stores it as `TOKEN_PERMISSION`; semantic enforcement is not implemented yet.

Permission tokens appear before declaration types and before parameter types.

```ink
set [rw-d] UINTN Value = 0;
set [r---] STRING Name;
set [rw-d] UINTN Compare ([r---] STRING A, [r---] STRING B) {
    return 0;
}
```

## Types and expressions

Built-in type tokens include `UINTN`, `INTN`, `CHAR8`, `CHAR16`, `CHAR32`, `FLOAT16`, `FLOAT32`, `FLOAT64`, `FLOAT128`, `BOOLEAN`, `VOID`, `AUTO` and `STRING`. Names beginning with `UINT` or `INT` followed only by digits are also recognized as integer type tokens.

Pointer depth is preserved in declarations, and `*Value` and `&Value` are parsed as prefix unary expressions.

The expression precedence from high to low is postfix calls and indexing, prefix unary operators, multiplicative operators, additive operators, comparisons, equality and assignment. Supported assignment operators are `=`, `+=`, `-=`, `*=` and `/=`.

The supported control-flow syntax includes `if`, `else`, `while`, `for`, `return`, `stop`, `resume` and `del`.

The `for` header is `for (Index, Limit, Step) { Body }`. Index access follows C postfix syntax: `Target[Index]`, including chained access such as `Matrix[I][J]`.

The parser stores the three `for` expressions as the loop variable, limit and step. It stores each index operation as an `AST_INDEX_EXPR` with target and index children. Array declarations, bounds checks and runtime evaluation are not implemented yet.

The parser preserves these constructs in the AST. Array semantics, bounds checking and runtime string/matrix operations remain future work.
