// Inker/Source/Parser/Parser.c
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#include <AST/AST.h>
#include <Parser/Parser.h>

STATIC VOID ParserAdvance(PARSER *Parser)
{
    Parser->Previous = Parser->Current;

    for (;;)
    {
        Parser->Current = LexerNextToken(Parser->Lexer);

        if (Parser->Current.Type != TOKEN_INVALID)
        {
            break;
        }

        if (!Parser->PanicMode)
        {
            DiagnosticsError(
                Parser->Diag,
                DIAG_STAGE_PARSER,
                Parser->Current.Line,
                Parser->Current.Column,
                Parser->Current.Length > 0 ? Parser->Current.Length : 1,
                "unexpected token"
            );
            Parser->PanicMode = TRUE;
        }
    }
}

STATIC BOOLEAN ParserMatch(PARSER *Parser, TOKENS Type)
{
    if (Parser->Current.Type != Type)
    {
        return FALSE;
    }

    ParserAdvance(Parser);
    return TRUE;
}

STATIC BOOLEAN ParserConsume(PARSER *Parser, TOKENS Type, CONST CHAR8 *Message)
{
    if (Parser->Current.Type == Type)
    {
        ParserAdvance(Parser);
        return TRUE;
    }

    if (!Parser->PanicMode)
    {
        DiagnosticsError(
            Parser->Diag,
            DIAG_STAGE_PARSER,
            Parser->Current.Line,
            Parser->Current.Column,
            Parser->Current.Length > 0 ? Parser->Current.Length : 1,
            "%s",
            Message
        );
        Parser->PanicMode = TRUE;
    }

    return FALSE;
}

STATIC VOID ParserSynchronize(PARSER *Parser)
{
    Parser->PanicMode = FALSE;

    while (Parser->Current.Type != TOKEN_EOF)
    {
        if (Parser->Previous.Type == TOKEN_SP_SEMICOLON)
        {
            return;
        }

        switch (Parser->Current.Type)
        {
            case TOKEN_KW_SET:
            case TOKEN_KW_IF:
            case TOKEN_KW_WHILE:
            case TOKEN_KW_RETURN:
            case TOKEN_KW_STOP:
            case TOKEN_KW_RESUME:
            case TOKEN_KW_DEL:
            case TOKEN_SP_RBRACE:
            {
                return;
            }
            default:
            {
                break;
            }
        }

        ParserAdvance(Parser);
    }
}

STATIC BOOLEAN IsTypeToken(TOKENS Type)
{
    switch (Type)
    {
        case TOKEN_TYPE_UINTN:
        case TOKEN_TYPE_INTN:
        case TOKEN_TYPE_CHAR8:
        case TOKEN_TYPE_CHAR16:
        case TOKEN_TYPE_CHAR32:
        case TOKEN_TYPE_FLOAT16:
        case TOKEN_TYPE_FLOAT32:
        case TOKEN_TYPE_FLOAT64:
        case TOKEN_TYPE_FLOAT128:
        case TOKEN_TYPE_BOOLEAN:
        case TOKEN_TYPE_VOID:
        case TOKEN_TYPE_AUTON:
        case TOKEN_TYPE_STRING:
        {
            return TRUE;
        }
        default:
        {
            return FALSE;
        }
    }
}

STATIC BOOLEAN IsAssignOp(TOKENS Type)
{
    switch (Type)
    {
        case TOKEN_OP_ASSIGN:
        case TOKEN_OP_PLUS_ASSIGN:
        case TOKEN_OP_MINUS_ASSIGN:
        case TOKEN_OP_STAR_ASSIGN:
        case TOKEN_OP_SLASH_ASSIGN:
        {
            return TRUE;
        }
        default:
        {
            return FALSE;
        }
    }
}

STATIC BOOLEAN IsAggregateKeyword(TOKENS Type)
{
    return Type == TOKEN_KW_CLASS ||
           Type == TOKEN_KW_STRUCT ||
           Type == TOKEN_KW_ENUM;
}

STATIC AST_KIND AggregateKindFromToken(TOKENS Type)
{
    switch (Type)
    {
        case TOKEN_KW_CLASS:
        {
            return AST_CLASS_DECL;
        }
        case TOKEN_KW_STRUCT:
        {
            return AST_STRUCT_DECL;
        }
        case TOKEN_KW_ENUM:
        {
            return AST_ENUM_DECL;
        }
        default:
        {
            return AST_STRUCT_DECL;
        }
    }
}

STATIC UINT32 ConsumePointerStars(PARSER *Parser)
{
    UINT32 Count = 0;

    while (ParserMatch(Parser, TOKEN_OP_STAR))
    {
        Count++;
    }

    return Count;
}

STATIC AST_NODE *ParseExpression(PARSER *Parser);
STATIC AST_NODE *ParseStatement(PARSER *Parser);
STATIC AST_NODE *ParseDeclaration(PARSER *Parser);

STATIC AST_NODE *ParsePrimary(PARSER *Parser)
{
    TOKEN Tok = Parser->Current;

    if (ParserMatch(Parser, TOKEN_LIT_INTEGER) ||
        ParserMatch(Parser, TOKEN_LIT_FLOAT)   ||
        ParserMatch(Parser, TOKEN_LIT_CHAR)    ||
        ParserMatch(Parser, TOKEN_LIT_STRING)  ||
        ParserMatch(Parser, TOKEN_KW_TRUE)     ||
        ParserMatch(Parser, TOKEN_KW_FALSE)    ||
        ParserMatch(Parser, TOKEN_KW_NULL))
    {
        AST_NODE *Node = ASTNewNode(AST_LITERAL_EXPR, Tok.Line, Tok.Column, Tok.Length);

        if (Node != NULL)
        {
            Node->As.Span = (AST_SPAN_DATA) {
                .Start  = Tok.Start,
                .Length = Tok.Length,
            };
        }

        return Node;
    }

    if (ParserMatch(Parser, TOKEN_IDENTIFIER))
    {
        AST_NODE *Node = ASTNewNode(AST_IDENTIFIER_EXPR, Tok.Line, Tok.Column, Tok.Length);

        if (Node != NULL)
        {
            Node->As.Span = (AST_SPAN_DATA) {
                .Start  = Tok.Start,
                .Length = Tok.Length,
            };
        }

        return Node;
    }

    if (ParserMatch(Parser, TOKEN_SP_LPAREN))
    {
        AST_NODE *Inner = ParseExpression(Parser);
        ParserConsume(Parser, TOKEN_SP_RPAREN, "expected ')' after expression");
        return Inner;
    }

    if (!Parser->PanicMode)
    {
        DiagnosticsError(
            Parser->Diag,
            DIAG_STAGE_PARSER,
            Tok.Line,
            Tok.Column,
            Tok.Length > 0 ? Tok.Length : 1,
            "expected expression"
        );
        Parser->PanicMode = TRUE;
    }

    ParserAdvance(Parser);
    return NULL;
}

STATIC AST_NODE *ParsePostfix(PARSER *Parser)
{
    AST_NODE *Expr = ParsePrimary(Parser);

    for (;;)
    {
        if (ParserMatch(Parser, TOKEN_SP_LPAREN))
        {
            TOKEN LParen = Parser->Previous;
            AST_NODE *Call = ASTNewNode(AST_CALL_EXPR, LParen.Line, LParen.Column, LParen.Length);

            if (Call != NULL)
            {
                Call->As.CallExpr.Callee = Expr;
                ASTListInit(&Call->As.CallExpr.Args);
            }

            if (Parser->Current.Type != TOKEN_SP_RPAREN)
            {
                for (;;)
                {
                    AST_NODE *Arg = ParseExpression(Parser);

                    if (Arg != NULL && Call != NULL)
                    {
                        ASTListAppend(&Call->As.CallExpr.Args, Arg);
                    }

                    if (!ParserMatch(Parser, TOKEN_SP_COMMA))
                    {
                        break;
                    }
                }
            }

            ParserConsume(Parser, TOKEN_SP_RPAREN, "expected ')' after arguments");
            Expr = Call;
            continue;
        }

        if (ParserMatch(Parser, TOKEN_SP_LBRACKET))
        {
            TOKEN OpenBracket = Parser->Previous;
            AST_NODE *Index = ParseExpression(Parser);
            ParserConsume(Parser, TOKEN_SP_RBRACKET, "expected ']' after index");
            AST_NODE *Node = ASTNewNode(AST_INDEX_EXPR, OpenBracket.Line, OpenBracket.Column, OpenBracket.Length);

            if (Node != NULL)
            {
                Node->As.IndexExpr = (AST_INDEX_EXPR_DATA) {
                    .Target = Expr,
                    .Index  = Index,
                };
            }

            Expr = Node;
            continue;
        }

        break;
    }

    return Expr;
}

STATIC AST_NODE *ParseUnary(PARSER *Parser)
{
    TOKEN Op = Parser->Current;

    if (ParserMatch(Parser, TOKEN_OP_MINUS)   ||
        ParserMatch(Parser, TOKEN_OP_NOT)     ||
        ParserMatch(Parser, TOKEN_OP_BIT_NOT) ||
        ParserMatch(Parser, TOKEN_OP_STAR)    ||
        ParserMatch(Parser, TOKEN_OP_BIT_AND))
    {
        AST_NODE *Operand = ParseUnary(Parser);
        AST_NODE *Node    = ASTNewNode(AST_UNARY_EXPR, Op.Line, Op.Column, Op.Length);

        if (Node != NULL)
        {
            Node->As.UnaryExpr = (AST_UNARY_EXPR_DATA) {
                .Op       = Op.Type,
                .Operand  = Operand,
                .IsPrefix = TRUE,
            };
        }

        return Node;
    }

    return ParsePostfix(Parser);
}

STATIC AST_NODE *ParseFactor(PARSER *Parser)
{
    AST_NODE *Left = ParseUnary(Parser);

    while (Parser->Current.Type == TOKEN_OP_STAR  ||
           Parser->Current.Type == TOKEN_OP_SLASH ||
           Parser->Current.Type == TOKEN_OP_PERCENT)
    {
        TOKEN Op        = Parser->Current;
        ParserAdvance(Parser);
        AST_NODE *Right = ParseUnary(Parser);
        AST_NODE *Node  = ASTNewNode(AST_BINARY_EXPR, Op.Line, Op.Column, Op.Length);

        if (Node != NULL)
        {
            Node->As.BinaryExpr = (AST_BINARY_EXPR_DATA) {
                .Op    = Op.Type,
                .Left  = Left,
                .Right = Right,
            };
        }

        Left = Node;
    }

    return Left;
}

STATIC AST_NODE *ParseTerm(PARSER *Parser)
{
    AST_NODE *Left = ParseFactor(Parser);

    while (Parser->Current.Type == TOKEN_OP_PLUS ||
           Parser->Current.Type == TOKEN_OP_MINUS)
    {
        TOKEN Op        = Parser->Current;
        ParserAdvance(Parser);
        AST_NODE *Right = ParseFactor(Parser);
        AST_NODE *Node  = ASTNewNode(AST_BINARY_EXPR, Op.Line, Op.Column, Op.Length);

        if (Node != NULL)
        {
            Node->As.BinaryExpr = (AST_BINARY_EXPR_DATA) {
                .Op    = Op.Type,
                .Left  = Left,
                .Right = Right,
            };
        }

        Left = Node;
    }

    return Left;
}

STATIC AST_NODE *ParseComparison(PARSER *Parser)
{
    AST_NODE *Left = ParseTerm(Parser);

    while (Parser->Current.Type == TOKEN_OP_LT  ||
           Parser->Current.Type == TOKEN_OP_LTE ||
           Parser->Current.Type == TOKEN_OP_GT  ||
           Parser->Current.Type == TOKEN_OP_GTE)
    {
        TOKEN Op        = Parser->Current;
        ParserAdvance(Parser);
        AST_NODE *Right = ParseTerm(Parser);
        AST_NODE *Node  = ASTNewNode(AST_BINARY_EXPR, Op.Line, Op.Column, Op.Length);

        if (Node != NULL)
        {
            Node->As.BinaryExpr = (AST_BINARY_EXPR_DATA) {
                .Op    = Op.Type,
                .Left  = Left,
                .Right = Right,
            };
        }

        Left = Node;
    }

    return Left;
}

STATIC AST_NODE *ParseEquality(PARSER *Parser)
{
    AST_NODE *Left = ParseComparison(Parser);

    while (Parser->Current.Type == TOKEN_OP_EQ ||
           Parser->Current.Type == TOKEN_OP_NEQ)
    {
        TOKEN Op        = Parser->Current;
        ParserAdvance(Parser);
        AST_NODE *Right = ParseComparison(Parser);
        AST_NODE *Node  = ASTNewNode(AST_BINARY_EXPR, Op.Line, Op.Column, Op.Length);

        if (Node != NULL)
        {
            Node->As.BinaryExpr = (AST_BINARY_EXPR_DATA) {
                .Op    = Op.Type,
                .Left  = Left,
                .Right = Right,
            };
        }

        Left = Node;
    }

    return Left;
}

STATIC AST_NODE *ParseAssignment(PARSER *Parser)
{
    AST_NODE *Target = ParseEquality(Parser);

    if (IsAssignOp(Parser->Current.Type))
    {
        TOKEN Op        = Parser->Current;
        ParserAdvance(Parser);
        AST_NODE *Value = ParseAssignment(Parser);
        AST_NODE *Node  = ASTNewNode(AST_ASSIGN_EXPR, Op.Line, Op.Column, Op.Length);

        if (Node != NULL)
        {
            Node->As.AssignExpr = (AST_ASSIGN_EXPR_DATA) {
                .Target = Target,
                .Op     = Op.Type,
                .Value  = Value,
            };
        }

        return Node;
    }

    return Target;
}

STATIC AST_NODE *ParseExpression(PARSER *Parser)
{
    return ParseAssignment(Parser);
}

STATIC AST_NODE *ParseBlock(PARSER *Parser)
{
    TOKEN OpenBrace = Parser->Previous;
    AST_NODE *Block = ASTNewNode(AST_BLOCK, OpenBrace.Line, OpenBrace.Column, OpenBrace.Length);

    if (Block != NULL)
    {
        ASTListInit(&Block->As.List);
    }

    while (Parser->Current.Type != TOKEN_SP_RBRACE &&
           Parser->Current.Type != TOKEN_EOF)
    {
        AST_NODE *Decl = ParseDeclaration(Parser);

        if (Parser->PanicMode)
        {
            ParserSynchronize(Parser);
        }

        if (Decl != NULL && Block != NULL)
        {
            ASTListAppend(&Block->As.List, Decl);
        }
    }

    ParserConsume(Parser, TOKEN_SP_RBRACE, "expected '}' after block");
    return Block;
}

STATIC AST_NODE *ParseIfStmt(PARSER *Parser)
{
    TOKEN KwIf = Parser->Previous;
    ParserConsume(Parser, TOKEN_SP_LPAREN, "expected '(' after 'if'");
    AST_NODE *Condition = ParseExpression(Parser);
    ParserConsume(Parser, TOKEN_SP_RPAREN, "expected ')' after condition");
    ParserConsume(Parser, TOKEN_SP_LBRACE, "expected '{' before 'if' body");
    AST_NODE *ThenBranch = ParseBlock(Parser);
    AST_NODE *ElseBranch = NULL;

    if (ParserMatch(Parser, TOKEN_KW_ELSE))
    {
        if (ParserMatch(Parser, TOKEN_KW_IF))
        {
            ElseBranch = ParseIfStmt(Parser);
        }
        else
        {
            ParserConsume(Parser, TOKEN_SP_LBRACE, "expected '{' before 'else' body");
            ElseBranch = ParseBlock(Parser);
        }
    }

    AST_NODE *Node = ASTNewNode(AST_IF_STMT, KwIf.Line, KwIf.Column, KwIf.Length);

    if (Node != NULL)
    {
        Node->As.IfStmt = (AST_IF_STMT_DATA) {
            .Condition  = Condition,
            .ThenBranch = ThenBranch,
            .ElseBranch = ElseBranch,
        };
    }

    return Node;
}

STATIC AST_NODE *ParseWhileStmt(PARSER *Parser)
{
    TOKEN KwWhile = Parser->Previous;
    ParserConsume(Parser, TOKEN_SP_LPAREN, "expected '(' after 'while'");
    AST_NODE *Condition = ParseExpression(Parser);
    ParserConsume(Parser, TOKEN_SP_RPAREN, "expected ')' after condition");
    ParserConsume(Parser, TOKEN_SP_LBRACE, "expected '{' before 'while' body");
    AST_NODE *Body = ParseBlock(Parser);
    AST_NODE *Node = ASTNewNode(AST_WHILE_STMT, KwWhile.Line, KwWhile.Column, KwWhile.Length);

    if (Node != NULL)
    {
        Node->As.WhileStmt = (AST_WHILE_STMT_DATA) {
            .Condition = Condition,
            .Body      = Body,
        };
    }

    return Node;
}

STATIC AST_NODE *ParseForStmt(PARSER *Parser)
{
    TOKEN KwFor = Parser->Previous;
    ParserConsume(Parser, TOKEN_SP_LPAREN, "expected '(' after 'for'");
    AST_NODE *Variable = ParseExpression(Parser);
    ParserConsume(Parser, TOKEN_SP_COMMA, "expected ',' after for variable");
    AST_NODE *Limit = ParseExpression(Parser);
    ParserConsume(Parser, TOKEN_SP_COMMA, "expected ',' after for limit");
    AST_NODE *Step = ParseExpression(Parser);
    ParserConsume(Parser, TOKEN_SP_RPAREN, "expected ')' after for clauses");
    ParserConsume(Parser, TOKEN_SP_LBRACE, "expected '{' before 'for' body");
    AST_NODE *Body = ParseBlock(Parser);
    AST_NODE *Node = ASTNewNode(AST_FOR_STMT, KwFor.Line, KwFor.Column, KwFor.Length);

    if (Node != NULL)
    {
        Node->As.ForStmt = (AST_FOR_STMT_DATA) {
            .Variable = Variable,
            .Limit    = Limit,
            .Step     = Step,
            .Body     = Body,
        };
    }

    return Node;
}

STATIC AST_NODE *ParseReturnStmt(PARSER *Parser)
{
    TOKEN KwReturn = Parser->Previous;
    AST_NODE *Value = NULL;

    if (Parser->Current.Type != TOKEN_SP_SEMICOLON)
    {
        Value = ParseExpression(Parser);
    }

    ParserConsume(Parser, TOKEN_SP_SEMICOLON, "expected ';' after return statement");
    AST_NODE *Node = ASTNewNode(AST_RETURN_STMT, KwReturn.Line, KwReturn.Column, KwReturn.Length);

    if (Node != NULL)
    {
        Node->As.ReturnStmt = (AST_RETURN_STMT_DATA) {
            .Value = Value,
        };
    }

    return Node;
}

STATIC AST_NODE *ParseStopStmt(PARSER *Parser)
{
    TOKEN KwStop = Parser->Previous;
    ParserConsume(Parser, TOKEN_SP_SEMICOLON, "expected ';' after 'stop'");
    return ASTNewNode(AST_STOP_STMT, KwStop.Line, KwStop.Column, KwStop.Length);
}

STATIC AST_NODE *ParseResumeStmt(PARSER *Parser)
{
    TOKEN KwResume = Parser->Previous;
    ParserConsume(Parser, TOKEN_SP_SEMICOLON, "expected ';' after 'resume'");
    return ASTNewNode(AST_RESUME_STMT, KwResume.Line, KwResume.Column, KwResume.Length);
}

STATIC AST_NODE *ParseDelStmt(PARSER *Parser)
{
    TOKEN KwDel = Parser->Previous;
    AST_NODE *Target = ParseExpression(Parser);
    ParserConsume(Parser, TOKEN_SP_SEMICOLON, "expected ';' after 'del'");
    AST_NODE *Node = ASTNewNode(AST_DEL_STMT, KwDel.Line, KwDel.Column, KwDel.Length);

    if (Node != NULL)
    {
        Node->As.ExprStmt = (AST_EXPR_STMT_DATA) {
            .Expr = Target,
        };
    }

    return Node;
}

STATIC VOID ParseFuncParamsAndBody(PARSER *Parser, AST_NODE_LIST *OutParams, AST_NODE **OutBody)
{
    ASTListInit(OutParams);
    *OutBody = NULL;

    if (Parser->Current.Type != TOKEN_SP_RPAREN)
    {
        BOOLEAN IsExplicitVoid = FALSE;

        if (Parser->Current.Type == TOKEN_TYPE_VOID)
        {
            TOKEN VoidTok = Parser->Current;
            ParserAdvance(Parser);

            if (Parser->Current.Type == TOKEN_SP_RPAREN)
            {
                IsExplicitVoid = TRUE;
            }
            else if (!Parser->PanicMode)
            {
                DiagnosticsError(
                    Parser->Diag,
                    DIAG_STAGE_PARSER,
                    VoidTok.Line,
                    VoidTok.Column,
                    VoidTok.Length > 0 ? VoidTok.Length : 1,
                    "'VOID' parameter cannot be followed by more parameters"
                );
                Parser->PanicMode = TRUE;
            }
        }

        if (!IsExplicitVoid)
        {
            while (Parser->Current.Type != TOKEN_SP_RPAREN &&
                   Parser->Current.Type != TOKEN_EOF)
            {
                if (!ParserConsume(Parser, TOKEN_PERMISSION, "expected permission '[...]' in parameter"))
                {
                    break;
                }

                TOKEN PermTok = Parser->Previous;
                UINT32 PtrDepth = ConsumePointerStars(Parser);
                TOKEN TypeTok = Parser->Current;

                if (IsTypeToken(TypeTok.Type) || TypeTok.Type == TOKEN_IDENTIFIER)
                {
                    ParserAdvance(Parser);
                    PtrDepth += ConsumePointerStars(Parser);
                }
                else
                {
                    if (!Parser->PanicMode)
                    {
                        DiagnosticsError(
                            Parser->Diag,
                            DIAG_STAGE_PARSER,
                            TypeTok.Line,
                            TypeTok.Column,
                            TypeTok.Length > 0 ? TypeTok.Length : 1,
                            "expected parameter type"
                        );
                        Parser->PanicMode = TRUE;
                    }
                    break;
                }

                TOKEN ParamName = Parser->Current;

                if (!ParserConsume(Parser, TOKEN_IDENTIFIER, "expected parameter name"))
                {
                    break;
                }

                AST_NODE *Param = ASTNewNode(AST_VAR_DECL, PermTok.Line, PermTok.Column, PermTok.Length);

                if (Param != NULL)
                {
                    Param->As.VarDecl = (AST_VAR_DECL_DATA) {
                        .Name             = ParamName.Start,
                        .NameLength       = ParamName.Length,
                        .TypeToken        = TypeTok.Type,
                        .TypeName         = TypeTok.Start,
                        .TypeNameLength   = TypeTok.Length,
                        .PointerDepth     = PtrDepth,
                        .Permission       = PermTok.Start,
                        .PermissionLength = PermTok.Length,
                        .Initializer      = NULL,
                    };
                    ASTListAppend(OutParams, Param);
                }

                if (!ParserMatch(Parser, TOKEN_SP_COMMA))
                {
                    break;
                }
            }
        }
    }

    ParserConsume(Parser, TOKEN_SP_RPAREN, "expected ')' after parameter list");
    ParserConsume(Parser, TOKEN_SP_LBRACE, "expected '{' before function body");
    *OutBody = ParseBlock(Parser);
}

STATIC AST_NODE *ParseAggregateDecl(
    PARSER      *Parser,
    TOKEN        KwSet,
    CONST CHAR8 *PermStart,
    UINT64       PermLen,
    TOKEN        KindTok
)
{
    TOKEN AggName = Parser->Current;

    if (!ParserConsume(Parser, TOKEN_IDENTIFIER, "expected name after aggregate keyword"))
    {
        return NULL;
    }

    ParserConsume(Parser, TOKEN_SP_LBRACE, "expected '{' before aggregate body");
    AST_NODE *Node = ASTNewNode(AggregateKindFromToken(KindTok.Type), KwSet.Line, KwSet.Column, KwSet.Length);

    if (Node != NULL)
    {
        Node->As.AggregateDecl = (AST_AGGREGATE_DECL_DATA) {
            .Name             = AggName.Start,
            .NameLength       = AggName.Length,
            .Permission       = PermStart,
            .PermissionLength = PermLen,
        };
        ASTListInit(&Node->As.AggregateDecl.Members);
    }

    while (Parser->Current.Type != TOKEN_SP_RBRACE &&
           Parser->Current.Type != TOKEN_EOF)
    {
        if (KindTok.Type == TOKEN_KW_ENUM)
        {
            TOKEN EnumName = Parser->Current;

            if (!ParserConsume(Parser, TOKEN_IDENTIFIER, "expected enum member name"))
            {
                ParserSynchronize(Parser);
                continue;
            }

            AST_NODE *InitExpr = NULL;

            if (ParserMatch(Parser, TOKEN_OP_ASSIGN))
            {
                InitExpr = ParseExpression(Parser);
            }

            ParserConsume(Parser, TOKEN_SP_SEMICOLON, "expected ';' after enum member");

            if (Parser->PanicMode)
            {
                ParserSynchronize(Parser);
                ASTDestroy(InitExpr);
                continue;
            }

            AST_NODE *Member = ASTNewNode(AST_VAR_DECL, EnumName.Line, EnumName.Column, EnumName.Length);

            if (Member != NULL)
            {
                Member->As.VarDecl = (AST_VAR_DECL_DATA) {
                    .Name             = EnumName.Start,
                    .NameLength       = EnumName.Length,
                    .TypeToken        = TOKEN_TYPE_UINTN,
                    .TypeName         = "UINTN",
                    .TypeNameLength   = 5,
                    .PointerDepth     = 0,
                    .Permission       = PermStart,
                    .PermissionLength = PermLen,
                    .Initializer      = InitExpr,
                };

                if (Node != NULL)
                {
                    ASTListAppend(&Node->As.AggregateDecl.Members, Member);
                }
                else
                {
                    ASTDestroy(Member);
                }
            }
        }
        else
        {
            AST_NODE *Member = ParseDeclaration(Parser);

            if (Parser->PanicMode)
            {
                ParserSynchronize(Parser);
            }

            if (Member != NULL)
            {
                if (KindTok.Type == TOKEN_KW_STRUCT && Member->Kind == AST_FUNC_DECL)
                {
                    DiagnosticsError(
                        Parser->Diag,
                        DIAG_STAGE_PARSER,
                        Member->Line,
                        Member->Column,
                        Member->Length > 0 ? Member->Length : 1,
                        "functions are not allowed inside 'struct'"
                    );
                }

                if (Node != NULL)
                {
                    ASTListAppend(&Node->As.AggregateDecl.Members, Member);
                }
                else
                {
                    ASTDestroy(Member);
                }
            }
        }
    }

    ParserConsume(Parser, TOKEN_SP_RBRACE, "expected '}' after aggregate body");
    return Node;
}

STATIC AST_NODE *ParseSetDecl(PARSER *Parser)
{
    TOKEN KwSet = Parser->Previous;

    if (!ParserConsume(Parser, TOKEN_PERMISSION, "expected permission '[...]' in 'set' declaration"))
    {
        return NULL;
    }

    CONST CHAR8 *PermStart = Parser->Previous.Start;
    UINT64 PermLen = Parser->Previous.Length;

    if (IsAggregateKeyword(Parser->Current.Type))
    {
        TOKEN KindTok = Parser->Current;
        ParserAdvance(Parser);
        return ParseAggregateDecl(Parser, KwSet, PermStart, PermLen, KindTok);
    }

    UINT32 PtrDepth = ConsumePointerStars(Parser);
    TOKEN TypeTok = Parser->Current;

    if (IsTypeToken(TypeTok.Type) || TypeTok.Type == TOKEN_IDENTIFIER)
    {
        ParserAdvance(Parser);
        PtrDepth += ConsumePointerStars(Parser);
    }
    else
    {
        if (!Parser->PanicMode)
        {
            DiagnosticsError(
                Parser->Diag,
                DIAG_STAGE_PARSER,
                TypeTok.Line,
                TypeTok.Column,
                TypeTok.Length > 0 ? TypeTok.Length : 1,
                "expected type in 'set' declaration"
            );
            Parser->PanicMode = TRUE;
        }
        return NULL;
    }

    TOKEN NameTok = Parser->Current;

    if (!ParserConsume(Parser, TOKEN_IDENTIFIER, "expected identifier in 'set' declaration"))
    {
        return NULL;
    }

    if (ParserMatch(Parser, TOKEN_SP_LPAREN))
    {
        AST_NODE *Node = ASTNewNode(AST_FUNC_DECL, KwSet.Line, KwSet.Column, KwSet.Length);
        AST_NODE_LIST Params;
        AST_NODE *Body = NULL;

        ParseFuncParamsAndBody(Parser, &Params, &Body);

        if (Node != NULL)
        {
            Node->As.FuncDecl = (AST_FUNC_DECL_DATA) {
                .Name                 = NameTok.Start,
                .NameLength           = NameTok.Length,
                .ReturnTypeToken      = TypeTok.Type,
                .ReturnTypeName       = TypeTok.Start,
                .ReturnTypeNameLength = TypeTok.Length,
                .ReturnPointerDepth   = PtrDepth,
                .Permission           = PermStart,
                .PermissionLength     = PermLen,
                .Params               = Params,
                .Body                 = Body,
            };
        }
        else
        {
            for (UINT64 i = 0; i < Params.Count; i++)
            {
                ASTDestroy(Params.Items[i]);
            }
            ASTDestroy(Body);
        }

        return Node;
    }

    AST_NODE *InitExpr = NULL;

    if (ParserMatch(Parser, TOKEN_OP_ASSIGN))
    {
        InitExpr = ParseExpression(Parser);
    }

    ParserConsume(Parser, TOKEN_SP_SEMICOLON, "expected ';' after variable declaration");
    AST_NODE *Node = ASTNewNode(AST_VAR_DECL, KwSet.Line, KwSet.Column, KwSet.Length);

    if (Node != NULL)
    {
        Node->As.VarDecl = (AST_VAR_DECL_DATA) {
            .Name             = NameTok.Start,
            .NameLength       = NameTok.Length,
            .TypeToken        = TypeTok.Type,
            .TypeName         = TypeTok.Start,
            .TypeNameLength   = TypeTok.Length,
            .PointerDepth     = PtrDepth,
            .Permission       = PermStart,
            .PermissionLength = PermLen,
            .Initializer      = InitExpr,
        };
    }

    return Node;
}

STATIC AST_NODE *ParseStatement(PARSER *Parser)
{
    if (ParserMatch(Parser, TOKEN_KW_IF))
    {
        return ParseIfStmt(Parser);
    }

    if (ParserMatch(Parser, TOKEN_KW_WHILE))
    {
        return ParseWhileStmt(Parser);
    }

    if (ParserMatch(Parser, TOKEN_KW_FOR))
    {
        return ParseForStmt(Parser);
    }

    if (ParserMatch(Parser, TOKEN_KW_RETURN))
    {
        return ParseReturnStmt(Parser);
    }

    if (ParserMatch(Parser, TOKEN_KW_STOP))
    {
        return ParseStopStmt(Parser);
    }

    if (ParserMatch(Parser, TOKEN_KW_RESUME))
    {
        return ParseResumeStmt(Parser);
    }

    if (ParserMatch(Parser, TOKEN_KW_DEL))
    {
        return ParseDelStmt(Parser);
    }

    if (ParserMatch(Parser, TOKEN_SP_LBRACE))
    {
        return ParseBlock(Parser);
    }

    TOKEN Anchor = Parser->Current;
    AST_NODE *Expr = ParseExpression(Parser);
    ParserConsume(Parser, TOKEN_SP_SEMICOLON, "expected ';' after expression");
    AST_NODE *Stmt = ASTNewNode(AST_EXPR_STMT, Anchor.Line, Anchor.Column, Anchor.Length);

    if (Stmt != NULL)
    {
        Stmt->As.ExprStmt = (AST_EXPR_STMT_DATA) {
            .Expr = Expr,
        };
    }

    return Stmt;
}

STATIC AST_NODE *ParseDeclaration(PARSER *Parser)
{
    if (ParserMatch(Parser, TOKEN_KW_SET))
    {
        return ParseSetDecl(Parser);
    }

    return ParseStatement(Parser);
}

VOID ParserInit(PARSER *Parser, LEXER *Lexer, DIAG_CONTEXT *Diag)
{
    if (Parser == NULL)
    {
        return;
    }

    *Parser = (PARSER) {
        .Lexer     = Lexer,
        .Diag      = Diag,
        .Current   = {0},
        .Previous  = {0},
        .PanicMode = FALSE,
    };
    ParserAdvance(Parser);
}

AST_NODE *ParserParseProgram(PARSER *Parser)
{
    AST_NODE *Root = ASTNewNode(AST_PROGRAM, Parser->Current.Line, Parser->Current.Column, Parser->Current.Length);

    if (Root != NULL)
    {
        ASTListInit(&Root->As.List);
    }

    while (Parser->Current.Type != TOKEN_EOF)
    {
        AST_NODE *Decl = ParseDeclaration(Parser);

        if (Parser->PanicMode)
        {
            ParserSynchronize(Parser);
        }

        if (Decl != NULL && Root != NULL)
        {
            ASTListAppend(&Root->As.List, Decl);
        }
    }

    return Root;
}

VOID AstFree(AST_NODE *Node)
{
    ASTDestroy(Node);
}
