// Inker/Source/AST/ASTDump.c
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#include <AST/ASTDump.h>

STATIC VOID PrintIndent(FILE *Out, UINT32 Indent)
{
    for (UINT32 i = 0; i < Indent; i++)
    {
        fputs("  ", Out);
    }
}

STATIC VOID PrintType(FILE *Out, TOKENS TypeToken, CONST CHAR8 *TypeName, UINT64 TypeNameLength, UINT32 PointerDepth)
{
    if (TypeName != NULL && TypeNameLength > 0)
    {
        fprintf(Out, "%.*s", (int) TypeNameLength, TypeName);
    }
    else
    {
        fprintf(Out, "%d", (int) TypeToken);
    }

    for (UINT32 i = 0; i < PointerDepth; i++)
    {
        fputc('*', Out);
    }
}

STATIC CONST CHAR8 *OpName(TOKENS Op)
{
    switch (Op)
    {
        case TOKEN_OP_PLUS:
        {
            return "+";
        }
        case TOKEN_OP_MINUS:
        {
            return "-";
        }
        case TOKEN_OP_STAR:
        {
            return "*";
        }
        case TOKEN_OP_SLASH:
        {
            return "/";
        }
        case TOKEN_OP_PERCENT:
        {
            return "%";
        }
        case TOKEN_OP_EQ:
        {
            return "==";
        }
        case TOKEN_OP_NEQ:
        {
            return "!=";
        }
        case TOKEN_OP_LT:
        {
            return "<";
        }
        case TOKEN_OP_LTE:
        {
            return "<=";
        }
        case TOKEN_OP_GT:
        {
            return ">";
        }
        case TOKEN_OP_GTE:
        {
            return ">=";
        }
        case TOKEN_OP_NOT:
        {
            return "!";
        }
        case TOKEN_OP_BIT_NOT:
        {
            return "~";
        }
        case TOKEN_OP_BIT_AND:
        {
            return "&";
        }
        case TOKEN_OP_ASSIGN:
        {
            return "=";
        }
        case TOKEN_OP_PLUS_ASSIGN:
        {
            return "+=";
        }
        case TOKEN_OP_MINUS_ASSIGN:
        {
            return "-=";
        }
        case TOKEN_OP_STAR_ASSIGN:
        {
            return "*=";
        }
        case TOKEN_OP_SLASH_ASSIGN:
        {
            return "/=";
        }
        default:
        {
            return "?";
        }
    }
}

VOID ASTDump(CONST AST_NODE *Node, FILE *Out, UINT32 Indent)
{
    if (Node == NULL || Out == NULL)
    {
        return;
    }

    PrintIndent(Out, Indent);

    switch (Node->Kind)
    {
        case AST_PROGRAM:
        {
            fprintf(Out, "Program [%u:%u]\n", Node->Line, Node->Column);

            for (UINT64 i = 0; i < Node->As.List.Count; i++)
            {
                ASTDump(Node->As.List.Items[i], Out, Indent + 1);
            }
            break;
        }
        case AST_BLOCK:
        {
            fprintf(Out, "Block [%u:%u]\n", Node->Line, Node->Column);

            for (UINT64 i = 0; i < Node->As.List.Count; i++)
            {
                ASTDump(Node->As.List.Items[i], Out, Indent + 1);
            }
            break;
        }
        case AST_VAR_DECL:
        {
            fprintf(Out, "VarDecl name=\"%.*s\" type=", (int) Node->As.VarDecl.NameLength, Node->As.VarDecl.Name != NULL ? Node->As.VarDecl.Name : "");
            PrintType(
                Out,
                Node->As.VarDecl.TypeToken,
                Node->As.VarDecl.TypeName,
                Node->As.VarDecl.TypeNameLength,
                Node->As.VarDecl.PointerDepth
            );

            if (Node->As.VarDecl.Permission != NULL && Node->As.VarDecl.PermissionLength > 0)
            {
                fprintf(Out, " perm=\"%.*s\"", (int) Node->As.VarDecl.PermissionLength, Node->As.VarDecl.Permission);
            }

            fprintf(Out, " [%u:%u]\n", Node->Line, Node->Column);

            if (Node->As.VarDecl.Initializer != NULL)
            {
                ASTDump(Node->As.VarDecl.Initializer, Out, Indent + 1);
            }
            break;
        }
        case AST_FUNC_DECL:
        {
            fprintf(Out, "FuncDecl name=\"%.*s\" ret=", (int) Node->As.FuncDecl.NameLength, Node->As.FuncDecl.Name != NULL ? Node->As.FuncDecl.Name : "");
            PrintType(
                Out,
                Node->As.FuncDecl.ReturnTypeToken,
                Node->As.FuncDecl.ReturnTypeName,
                Node->As.FuncDecl.ReturnTypeNameLength,
                Node->As.FuncDecl.ReturnPointerDepth
            );

            if (Node->As.FuncDecl.Permission != NULL && Node->As.FuncDecl.PermissionLength > 0)
            {
                fprintf(Out, " perm=\"%.*s\"", (int) Node->As.FuncDecl.PermissionLength, Node->As.FuncDecl.Permission);
            }

            fprintf(Out, " [%u:%u]\n", Node->Line, Node->Column);

            for (UINT64 i = 0; i < Node->As.FuncDecl.Params.Count; i++)
            {
                ASTDump(Node->As.FuncDecl.Params.Items[i], Out, Indent + 1);
            }

            if (Node->As.FuncDecl.Body != NULL)
            {
                ASTDump(Node->As.FuncDecl.Body, Out, Indent + 1);
            }
            break;
        }
        case AST_STRUCT_DECL:
        case AST_CLASS_DECL:
        case AST_ENUM_DECL:
        {
            CONST CHAR8 *KindName = Node->Kind == AST_STRUCT_DECL ? "StructDecl" :
                                    Node->Kind == AST_CLASS_DECL  ? "ClassDecl"  : "EnumDecl";

            fprintf(Out, "%s name=\"%.*s\"", KindName, (int) Node->As.AggregateDecl.NameLength, Node->As.AggregateDecl.Name != NULL ? Node->As.AggregateDecl.Name : "");

            if (Node->As.AggregateDecl.Permission != NULL && Node->As.AggregateDecl.PermissionLength > 0)
            {
                fprintf(Out, " perm=\"%.*s\"", (int) Node->As.AggregateDecl.PermissionLength, Node->As.AggregateDecl.Permission);
            }

            fprintf(Out, " [%u:%u]\n", Node->Line, Node->Column);

            for (UINT64 i = 0; i < Node->As.AggregateDecl.Members.Count; i++)
            {
                ASTDump(Node->As.AggregateDecl.Members.Items[i], Out, Indent + 1);
            }
            break;
        }
        case AST_IF_STMT:
        {
            fprintf(Out, "IfStmt [%u:%u]\n", Node->Line, Node->Column);
            ASTDump(Node->As.IfStmt.Condition, Out, Indent + 1);
            ASTDump(Node->As.IfStmt.ThenBranch, Out, Indent + 1);

            if (Node->As.IfStmt.ElseBranch != NULL)
            {
                ASTDump(Node->As.IfStmt.ElseBranch, Out, Indent + 1);
            }
            break;
        }
        case AST_WHILE_STMT:
        {
            fprintf(Out, "WhileStmt [%u:%u]\n", Node->Line, Node->Column);
            ASTDump(Node->As.WhileStmt.Condition, Out, Indent + 1);
            ASTDump(Node->As.WhileStmt.Body, Out, Indent + 1);
            break;
        }
        case AST_FOR_STMT:
        {
            fprintf(Out, "ForStmt [%u:%u]\n", Node->Line, Node->Column);
            ASTDump(Node->As.ForStmt.Variable, Out, Indent + 1);
            ASTDump(Node->As.ForStmt.Limit, Out, Indent + 1);
            ASTDump(Node->As.ForStmt.Step, Out, Indent + 1);
            ASTDump(Node->As.ForStmt.Body, Out, Indent + 1);
            break;
        }
        case AST_RETURN_STMT:
        {
            fprintf(Out, "ReturnStmt [%u:%u]\n", Node->Line, Node->Column);

            if (Node->As.ReturnStmt.Value != NULL)
            {
                ASTDump(Node->As.ReturnStmt.Value, Out, Indent + 1);
            }
            break;
        }
        case AST_STOP_STMT:
        {
            fprintf(Out, "StopStmt [%u:%u]\n", Node->Line, Node->Column);
            break;
        }
        case AST_RESUME_STMT:
        {
            fprintf(Out, "ResumeStmt [%u:%u]\n", Node->Line, Node->Column);
            break;
        }
        case AST_DEL_STMT:
        {
            fprintf(Out, "DelStmt [%u:%u]\n", Node->Line, Node->Column);

            if (Node->As.ExprStmt.Expr != NULL)
            {
                ASTDump(Node->As.ExprStmt.Expr, Out, Indent + 1);
            }
            break;
        }
        case AST_EXPR_STMT:
        {
            fprintf(Out, "ExprStmt [%u:%u]\n", Node->Line, Node->Column);

            if (Node->As.ExprStmt.Expr != NULL)
            {
                ASTDump(Node->As.ExprStmt.Expr, Out, Indent + 1);
            }
            break;
        }
        case AST_BINARY_EXPR:
        {
            fprintf(Out, "BinaryExpr op=\"%s\" [%u:%u]\n", OpName(Node->As.BinaryExpr.Op), Node->Line, Node->Column);
            ASTDump(Node->As.BinaryExpr.Left, Out, Indent + 1);
            ASTDump(Node->As.BinaryExpr.Right, Out, Indent + 1);
            break;
        }
        case AST_UNARY_EXPR:
        {
            fprintf(Out, "UnaryExpr op=\"%s\" [%u:%u]\n", OpName(Node->As.UnaryExpr.Op), Node->Line, Node->Column);
            ASTDump(Node->As.UnaryExpr.Operand, Out, Indent + 1);
            break;
        }
        case AST_ASSIGN_EXPR:
        {
            fprintf(Out, "AssignExpr op=\"%s\" [%u:%u]\n", OpName(Node->As.AssignExpr.Op), Node->Line, Node->Column);
            ASTDump(Node->As.AssignExpr.Target, Out, Indent + 1);
            ASTDump(Node->As.AssignExpr.Value, Out, Indent + 1);
            break;
        }
        case AST_CALL_EXPR:
        {
            fprintf(Out, "CallExpr [%u:%u]\n", Node->Line, Node->Column);
            ASTDump(Node->As.CallExpr.Callee, Out, Indent + 1);

            for (UINT64 i = 0; i < Node->As.CallExpr.Args.Count; i++)
            {
                ASTDump(Node->As.CallExpr.Args.Items[i], Out, Indent + 1);
            }
            break;
        }
        case AST_INDEX_EXPR:
        {
            fprintf(Out, "IndexExpr [%u:%u]\n", Node->Line, Node->Column);
            ASTDump(Node->As.IndexExpr.Target, Out, Indent + 1);
            ASTDump(Node->As.IndexExpr.Index, Out, Indent + 1);
            break;
        }
        case AST_IDENTIFIER_EXPR:
        {
            fprintf(Out, "Ident \"%.*s\" [%u:%u]\n", (int) Node->As.Span.Length, Node->As.Span.Start != NULL ? Node->As.Span.Start : "", Node->Line, Node->Column);
            break;
        }
        case AST_LITERAL_EXPR:
        {
            fprintf(Out, "Literal \"%.*s\" [%u:%u]\n", (int) Node->As.Span.Length, Node->As.Span.Start != NULL ? Node->As.Span.Start : "", Node->Line, Node->Column);
            break;
        }
        default:
        {
            fprintf(Out, "Node(%d) [%u:%u]\n", (int) Node->Kind, Node->Line, Node->Column);
            break;
        }
    }
}
