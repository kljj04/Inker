// Inker/Source/AST/AST.c
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#include <AST/AST.h>
#include <stdlib.h>

AST_NODE *ASTNewNode(AST_KIND Kind, UINT32 Line, UINT32 Column, UINT64 Length)
{
    AST_NODE *Node = (AST_NODE *) calloc(1, sizeof(AST_NODE));

    if (Node == NULL)
    {
        return NULL;
    }

    *Node = (AST_NODE) {
        .Kind   = Kind,
        .Line   = Line,
        .Column = Column,
        .Length = Length,
    };
    return Node;
}

VOID ASTListInit(AST_NODE_LIST *List)
{
    if (List == NULL)
    {
        return;
    }

    *List = (AST_NODE_LIST) {
        .Items    = NULL,
        .Count    = 0,
        .Capacity = 0,
    };
}

BOOLEAN ASTListAppend(AST_NODE_LIST *List, AST_NODE *Node)
{
    if (List == NULL || Node == NULL)
    {
        return FALSE;
    }

    if (List->Count >= List->Capacity)
    {
        UINT64     NewCap   = List->Capacity == 0 ? 8 : List->Capacity * 2;
        AST_NODE **NewItems = (AST_NODE **) realloc(List->Items, (size_t) NewCap * sizeof(AST_NODE *));

        if (NewItems == NULL)
        {
            return FALSE;
        }

        List->Items    = NewItems;
        List->Capacity = NewCap;
    }

    List->Items[List->Count++] = Node;
    return TRUE;
}

STATIC VOID ASTListDestroy(AST_NODE_LIST *List)
{
    if (List == NULL)
    {
        return;
    }

    for (UINT64 i = 0; i < List->Count; i++)
    {
        ASTDestroy(List->Items[i]);
    }

    free(List->Items);
    *List = (AST_NODE_LIST) {
        .Items    = NULL,
        .Count    = 0,
        .Capacity = 0,
    };
}

VOID ASTDestroy(AST_NODE *Node)
{
    if (Node == NULL)
    {
        return;
    }

    switch (Node->Kind)
    {
        case AST_PROGRAM:
        case AST_BLOCK:
        {
            ASTListDestroy(&Node->As.List);
            break;
        }
        case AST_VAR_DECL:
        {
            ASTDestroy(Node->As.VarDecl.Initializer);
            break;
        }
        case AST_FUNC_DECL:
        {
            ASTListDestroy(&Node->As.FuncDecl.Params);
            ASTDestroy(Node->As.FuncDecl.Body);
            break;
        }
        case AST_STRUCT_DECL:
        case AST_CLASS_DECL:
        case AST_ENUM_DECL:
        {
            ASTListDestroy(&Node->As.AggregateDecl.Members);
            break;
        }
        case AST_IF_STMT:
        {
            ASTDestroy(Node->As.IfStmt.Condition);
            ASTDestroy(Node->As.IfStmt.ThenBranch);
            ASTDestroy(Node->As.IfStmt.ElseBranch);
            break;
        }
        case AST_WHILE_STMT:
        {
            ASTDestroy(Node->As.WhileStmt.Condition);
            ASTDestroy(Node->As.WhileStmt.Body);
            break;
        }
        case AST_FOR_STMT:
        {
            ASTDestroy(Node->As.ForStmt.Variable);
            ASTDestroy(Node->As.ForStmt.Limit);
            ASTDestroy(Node->As.ForStmt.Step);
            ASTDestroy(Node->As.ForStmt.Body);
            break;
        }
        case AST_RETURN_STMT:
        {
            ASTDestroy(Node->As.ReturnStmt.Value);
            break;
        }
        case AST_DEL_STMT:
        case AST_EXPR_STMT:
        {
            ASTDestroy(Node->As.ExprStmt.Expr);
            break;
        }
        case AST_BINARY_EXPR:
        {
            ASTDestroy(Node->As.BinaryExpr.Left);
            ASTDestroy(Node->As.BinaryExpr.Right);
            break;
        }
        case AST_UNARY_EXPR:
        {
            ASTDestroy(Node->As.UnaryExpr.Operand);
            break;
        }
        case AST_ASSIGN_EXPR:
        {
            ASTDestroy(Node->As.AssignExpr.Target);
            ASTDestroy(Node->As.AssignExpr.Value);
            break;
        }
        case AST_CALL_EXPR:
        {
            ASTDestroy(Node->As.CallExpr.Callee);
            ASTListDestroy(&Node->As.CallExpr.Args);
            break;
        }
        case AST_INDEX_EXPR:
        {
            ASTDestroy(Node->As.IndexExpr.Target);
            ASTDestroy(Node->As.IndexExpr.Index);
            break;
        }
        default:
        {
            break;
        }
    }

    free(Node);
}
