// Inker/Include/Parser/Parser.h
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#pragma once

#include <AST/AST.h>
#include <Diagnostics/Diagnostics.h>
#include <Lexer/Lexer.h>
#include <Lexer/Tokens.h>
#include <Types.h>

typedef struct
{
    LEXER        *Lexer;
    DIAG_CONTEXT *Diag;
    TOKEN         Current;
    TOKEN         Previous;
    BOOLEAN       PanicMode;
} PARSER;

VOID      ParserInit(PARSER *Parser, LEXER *Lexer, DIAG_CONTEXT *Diag);
AST_NODE *ParserParseProgram(PARSER *Parser);
VOID      AstFree(AST_NODE *Node);