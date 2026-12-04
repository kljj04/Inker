// Inker/Include/Lexer/Lexer.h
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#pragma once

#include <Types.h>
#include <Lexer/Tokens.h>

typedef struct
{
    CONST CHAR8 *Source;
    UINTN        Length;
    UINTN        Offset;
    UINT32       Line;
    UINT32       Column;
    UINT32       InterpolationDepth;
    BOOLEAN      InString;
    BOOLEAN      PendingInterpolation;
} LEXER;

VOID  LexerInit(LEXER *Lexer, CONST CHAR8 *Source, UINTN Length);
TOKEN LexerNextToken(LEXER *Lexer);