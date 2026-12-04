# Compiler architecture

[한국어 버전](../ko_KR/Architecture.md) · [Documentation index](README.md)

The current pipeline is source loading, lexing, recursive-descent parsing, AST ownership, AST dumping and diagnostics. `inker` is currently a frontend and AST dumper; code generation and runtime execution are not implemented.

Important nodes include `AST_FUNC_DECL`, `AST_VAR_DECL`, `AST_IF_STMT`, `AST_WHILE_STMT`, `AST_FOR_STMT`, `AST_CALL_EXPR`, `AST_INDEX_EXPR` and `AST_ASSIGN_EXPR`.
