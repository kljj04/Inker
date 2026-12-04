// Inker/Include/AST/AST.h
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#pragma once

#include <Lexer/Tokens.h>
#include <Types.h>

typedef enum
{
    AST_PROGRAM = 0,
    AST_BLOCK,
    AST_VAR_DECL,
    AST_FUNC_DECL,
    AST_STRUCT_DECL,
    AST_CLASS_DECL,
    AST_ENUM_DECL,
    AST_IF_STMT,
    AST_WHILE_STMT,
    AST_FOR_STMT,
    AST_RETURN_STMT,
    AST_STOP_STMT,
    AST_RESUME_STMT,
    AST_DEL_STMT,
    AST_EXPR_STMT,
    AST_BINARY_EXPR,
    AST_UNARY_EXPR,
    AST_ASSIGN_EXPR,
    AST_CALL_EXPR,
    AST_MEMBER_EXPR,
    AST_INDEX_EXPR,
    AST_IDENTIFIER_EXPR,
    AST_LITERAL_EXPR,
    AST_INTERP_STRING_EXPR
} AST_KIND;

typedef struct AST_NODE AST_NODE;

typedef struct
{
    AST_NODE **Items;
    UINT64     Count;
    UINT64     Capacity;
} AST_NODE_LIST;

typedef struct
{
    CONST CHAR8 *Name;
    UINT64       NameLength;
    TOKENS       TypeToken;
    CONST CHAR8 *TypeName;
    UINT64       TypeNameLength;
    UINT32       PointerDepth;
    CONST CHAR8 *Permission;
    UINT64       PermissionLength;
    AST_NODE    *Initializer;
} AST_VAR_DECL_DATA;

typedef struct
{
    CONST CHAR8  *Name;
    UINT64        NameLength;
    TOKENS        ReturnTypeToken;
    CONST CHAR8  *ReturnTypeName;
    UINT64        ReturnTypeNameLength;
    UINT32        ReturnPointerDepth;
    CONST CHAR8  *Permission;
    UINT64        PermissionLength;
    AST_NODE_LIST Params;
    AST_NODE     *Body;
} AST_FUNC_DECL_DATA;

typedef struct
{
    CONST CHAR8  *Name;
    UINT64        NameLength;
    CONST CHAR8  *Permission;
    UINT64        PermissionLength;
    AST_NODE_LIST Members;
} AST_AGGREGATE_DECL_DATA;

typedef struct
{
    AST_NODE *Condition;
    AST_NODE *ThenBranch;
    AST_NODE *ElseBranch;
} AST_IF_STMT_DATA;

typedef struct
{
    AST_NODE *Condition;
    AST_NODE *Body;
} AST_WHILE_STMT_DATA;

typedef struct
{
    AST_NODE *Variable;
    AST_NODE *Limit;
    AST_NODE *Step;
    AST_NODE *Body;
} AST_FOR_STMT_DATA;

typedef struct
{
    AST_NODE *Value;
} AST_RETURN_STMT_DATA;

typedef struct
{
    AST_NODE *Expr;
} AST_EXPR_STMT_DATA;

typedef struct
{
    TOKENS    Op;
    AST_NODE *Left;
    AST_NODE *Right;
} AST_BINARY_EXPR_DATA;

typedef struct
{
    TOKENS    Op;
    AST_NODE *Operand;
    BOOLEAN   IsPrefix;
} AST_UNARY_EXPR_DATA;

typedef struct
{
    AST_NODE *Target;
    TOKENS    Op;
    AST_NODE *Value;
} AST_ASSIGN_EXPR_DATA;

typedef struct
{
    AST_NODE     *Callee;
    AST_NODE_LIST Args;
} AST_CALL_EXPR_DATA;

typedef struct
{
    AST_NODE *Target;
    AST_NODE *Index;
} AST_INDEX_EXPR_DATA;

typedef struct
{
    CONST CHAR8 *Start;
    UINT64       Length;
} AST_SPAN_DATA;

struct AST_NODE
{
    AST_KIND Kind;
    UINT32   Line;
    UINT32   Column;
    UINT64   Length;

    union
    {
        AST_NODE_LIST           List;
        AST_VAR_DECL_DATA       VarDecl;
        AST_FUNC_DECL_DATA      FuncDecl;
        AST_AGGREGATE_DECL_DATA AggregateDecl;
        AST_IF_STMT_DATA        IfStmt;
        AST_WHILE_STMT_DATA     WhileStmt;
        AST_FOR_STMT_DATA       ForStmt;
        AST_RETURN_STMT_DATA    ReturnStmt;
        AST_EXPR_STMT_DATA      ExprStmt;
        AST_BINARY_EXPR_DATA    BinaryExpr;
        AST_UNARY_EXPR_DATA     UnaryExpr;
        AST_ASSIGN_EXPR_DATA    AssignExpr;
        AST_CALL_EXPR_DATA      CallExpr;
        AST_INDEX_EXPR_DATA     IndexExpr;
        AST_SPAN_DATA           Span;
    } As;
};

AST_NODE *ASTNewNode(AST_KIND Kind, UINT32 Line, UINT32 Column, UINT64 Length);
VOID      ASTListInit(AST_NODE_LIST *List);
BOOLEAN   ASTListAppend(AST_NODE_LIST *List, AST_NODE *Node);
VOID      ASTDestroy(AST_NODE *Node);
