// Inker/Source/Lexer/Lexer.c
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#include <Lexer/Tokens.h>
#include <Lexer/Lexer.h>
#include <Types.h>
#include <string.h>

typedef struct
{
    CONST CHAR8 *Text;
    UINT64       Length;
    TOKENS       Type;
} KEYWORD_ENTRY;

typedef struct
{
    CHAR8  Ch;
    TOKENS Type;
} SINGLE_TOKEN_ENTRY;

STATIC CONST KEYWORD_ENTRY KEYWORDS[] = {
    {.Text = "if",       .Length = 2, .Type = TOKEN_KW_IF        },
    {.Text = "set",      .Length = 3, .Type = TOKEN_KW_SET       },
    {.Text = "del",      .Length = 3, .Type = TOKEN_KW_DEL       },
    {.Text = "for",      .Length = 3, .Type = TOKEN_KW_FOR       },
    {.Text = "else",     .Length = 4, .Type = TOKEN_KW_ELSE      },
    {.Text = "enum",     .Length = 4, .Type = TOKEN_KW_ENUM      },
    {.Text = "true",     .Length = 4, .Type = TOKEN_KW_TRUE      },
    {.Text = "null",     .Length = 4, .Type = TOKEN_KW_NULL      },
    {.Text = "stop",     .Length = 4, .Type = TOKEN_KW_STOP      },
    {.Text = "VOID",     .Length = 4, .Type = TOKEN_TYPE_VOID    },
    {.Text = "AUTO",     .Length = 4, .Type = TOKEN_TYPE_AUTON   },
    {.Text = "INTN",     .Length = 4, .Type = TOKEN_TYPE_INTN    },
    {.Text = "while",    .Length = 5, .Type = TOKEN_KW_WHILE     },
    {.Text = "false",    .Length = 5, .Type = TOKEN_KW_FALSE     },
    {.Text = "class",    .Length = 5, .Type = TOKEN_KW_CLASS     },
    {.Text = "CHAR8",    .Length = 5, .Type = TOKEN_TYPE_CHAR8   },
    {.Text = "UINTN",    .Length = 5, .Type = TOKEN_TYPE_UINTN   },
    {.Text = "struct",   .Length = 6, .Type = TOKEN_KW_STRUCT    },
    {.Text = "return",   .Length = 6, .Type = TOKEN_KW_RETURN    },
    {.Text = "resume",   .Length = 6, .Type = TOKEN_KW_RESUME    },
    {.Text = "CHAR16",   .Length = 6, .Type = TOKEN_TYPE_CHAR16  },
    {.Text = "CHAR32",   .Length = 6, .Type = TOKEN_TYPE_CHAR32  },
    {.Text = "STRING",   .Length = 6, .Type = TOKEN_TYPE_STRING  },
    {.Text = "FLOAT16",  .Length = 7, .Type = TOKEN_TYPE_FLOAT16 },
    {.Text = "FLOAT32",  .Length = 7, .Type = TOKEN_TYPE_FLOAT32 },
    {.Text = "FLOAT64",  .Length = 7, .Type = TOKEN_TYPE_FLOAT64 },
    {.Text = "BOOLEAN",  .Length = 7, .Type = TOKEN_TYPE_BOOLEAN },
    {.Text = "FLOAT128", .Length = 8, .Type = TOKEN_TYPE_FLOAT128},
    {.Text = "override", .Length = 8, .Type = TOKEN_KW_OVERRIDE  },
};

STATIC CONST SINGLE_TOKEN_ENTRY SINGLE_TOKENS[] = {
    {.Ch = '(', .Type = TOKEN_SP_LPAREN   },
    {.Ch = ')', .Type = TOKEN_SP_RPAREN   },
    {.Ch = '{', .Type = TOKEN_SP_LBRACE   },
    {.Ch = '}', .Type = TOKEN_SP_RBRACE   },
    {.Ch = '[', .Type = TOKEN_SP_LBRACKET },
    {.Ch = ']', .Type = TOKEN_SP_RBRACKET },
    {.Ch = ',', .Type = TOKEN_SP_COMMA    },
    {.Ch = '.', .Type = TOKEN_SP_DOT      },
    {.Ch = ':', .Type = TOKEN_SP_COLON    },
    {.Ch = ';', .Type = TOKEN_SP_SEMICOLON},
    {.Ch = '%', .Type = TOKEN_OP_PERCENT  },
    {.Ch = '^', .Type = TOKEN_OP_BIT_XOR  },
    {.Ch = '~', .Type = TOKEN_OP_BIT_NOT  },
};

STATIC TOKEN PeekToken(CONST LEXER *Lexer, CONST UINT64 Ahead)
{
    LEXER TempLexer = *Lexer;
    TOKEN Token     = LexerNextToken(&TempLexer);

    for (UINT64 i = 0; i < Ahead && Token.Type != TOKEN_EOF; i++)
    {
        Token = LexerNextToken(&TempLexer);
    }

    return Token;
}

STATIC CHAR8 PeekChar(CONST LEXER *Lexer)
{
    if (Lexer->Offset >= Lexer->Length)
    {
        return '\0';
    }

    return Lexer->Source[Lexer->Offset];
}

STATIC CHAR8 PeekNextChar(CONST LEXER *Lexer)
{
    if (Lexer->Offset + 1 >= Lexer->Length)
    {
        return '\0';
    }

    return Lexer->Source[Lexer->Offset + 1];
}

STATIC CHAR8 Advance(LEXER *Lexer)
{
    if (Lexer->Offset >= Lexer->Length)
    {
        return '\0';
    }

    CHAR8 Ch = Lexer->Source[Lexer->Offset++];

    if (Ch == '\n')
    {
        Lexer->Line++;
        Lexer->Column = 1;
    }
    else
    {
        Lexer->Column++;
    }

    return Ch;
}

STATIC BOOLEAN Match(LEXER *Lexer, CONST CHAR8 Expected)
{
    if (PeekChar(Lexer) != Expected)
    {
        return FALSE;
    }

    Advance(Lexer);
    return TRUE;
}

STATIC BOOLEAN SkipTrivia(LEXER *Lexer)
{
    for (;;)
    {
        while (PeekChar(Lexer) == ' ' || PeekChar(Lexer) == '\t' || PeekChar(Lexer) == '\r' || PeekChar(Lexer) == '\n')
        {
            Advance(Lexer);
        }

        if (PeekChar(Lexer) != '/')
        {
            return TRUE;
        }

        if (PeekNextChar(Lexer) == '/')
        {
            while (PeekChar(Lexer) != '\0' && PeekChar(Lexer) != '\n')
            {
                Advance(Lexer);
            }

            continue;
        }

        if (PeekNextChar(Lexer) == '*')
        {
            BOOLEAN Closed = FALSE;

            Advance(Lexer);
            Advance(Lexer);

            while (PeekChar(Lexer) != '\0')
            {
                if (PeekChar(Lexer) == '*' && PeekNextChar(Lexer) == '/')
                {
                    Advance(Lexer);
                    Advance(Lexer);
                    Closed = TRUE;
                    break;
                }

                Advance(Lexer);
            }

            if (!Closed)
            {
                return FALSE;
            }

            continue;
        }

        return TRUE;
    }
}

STATIC TOKENS MatchKeyword(CONST CHAR8 *Start, CONST UINT64 Length)
{
    UINT64 Count = sizeof(KEYWORDS) / sizeof(KEYWORDS[0]);

    for (UINT64 i = 0; i < Count; i++)
    {
        if (KEYWORDS[i].Length == Length && strncmp(Start, KEYWORDS[i].Text, Length) == 0)
        {
            return KEYWORDS[i].Type;
        }
    }

    return TOKEN_IDENTIFIER;
}

STATIC TOKENS MatchSingleToken(CONST CHAR8 Ch)
{
    UINT64 Count = sizeof(SINGLE_TOKENS) / sizeof(SINGLE_TOKENS[0]);

    for (UINT64 i = 0; i < Count; i++)
    {
        if (SINGLE_TOKENS[i].Ch == Ch)
        {
            return SINGLE_TOKENS[i].Type;
        }
    }

    return TOKEN_INVALID;
}

STATIC TOKENS ScanStringSegment(LEXER *Lexer, CONST CHAR8 *Start, UINT64 *OutLength)
{
    TOKENS SegType = TOKEN_INVALID;

    while (PeekChar(Lexer) != '\0')
    {
        CHAR8 Cur = PeekChar(Lexer);

        if (Cur == '\\')
        {
            Advance(Lexer);
            if (PeekChar(Lexer) != '\0')
            {
                Advance(Lexer);
            }
            continue;
        }

        if (Cur == '[')
        {
            Lexer->PendingInterpolation = TRUE;
            Lexer->InString             = FALSE;
            SegType                     = TOKEN_LIT_STRING;
            break;
        }

        if (Cur == '"')
        {
            Advance(Lexer);
            Lexer->InString = FALSE;
            SegType         = TOKEN_LIT_STRING;
            break;
        }

        Advance(Lexer);
    }

    if (SegType == TOKEN_INVALID)
    {
        Lexer->InString = FALSE;
    }

    *OutLength = (UINT64) (&Lexer->Source[Lexer->Offset] - Start);
    return SegType;
}

STATIC TOKENS LexerIdentify(LEXER *Lexer, CONST CHAR8 **OutStart, UINT64 *OutLength)
{
    CHAR8        Ch    = PeekChar(Lexer);
    CONST CHAR8 *Start = &Lexer->Source[Lexer->Offset];

    if (Lexer->InString)
    {
        *OutStart = Start;
        return ScanStringSegment(Lexer, Start, OutLength);
    }

    if (Ch == '\0')
    {
        *OutStart  = Start;
        *OutLength = 0;
        return TOKEN_EOF;
    }

    if (Ch == '"')
    {
        Advance(Lexer);
        Lexer->InString = TRUE;
        Start           = &Lexer->Source[Lexer->Offset];
        *OutStart       = Start;
        return ScanStringSegment(Lexer, Start, OutLength);
    }

    if (Ch == '\'')
    {
        Advance(Lexer);

        if (PeekChar(Lexer) == '\0' || PeekChar(Lexer) == '\n')
        {
            *OutStart  = Start;
            *OutLength = (UINT64) (&Lexer->Source[Lexer->Offset] - Start);
            return TOKEN_INVALID;
        }

        if (PeekChar(Lexer) == '\\')
        {
            Advance(Lexer);
            if (PeekChar(Lexer) == '\0')
            {
                *OutStart  = Start;
                *OutLength = (UINT64) (&Lexer->Source[Lexer->Offset] - Start);
                return TOKEN_INVALID;
            }
        }

        Advance(Lexer);

        if (PeekChar(Lexer) != '\'')
        {
            while (PeekChar(Lexer) != '\0' && PeekChar(Lexer) != '\'' && PeekChar(Lexer) != '\n')
            {
                Advance(Lexer);
            }
            if (PeekChar(Lexer) == '\'')
            {
                Advance(Lexer);
            }

            *OutStart  = Start;
            *OutLength = (UINT64) (&Lexer->Source[Lexer->Offset] - Start);
            return TOKEN_INVALID;
        }

        Advance(Lexer);
        *OutStart  = Start;
        *OutLength = (UINT64) (&Lexer->Source[Lexer->Offset] - Start);
        return TOKEN_LIT_CHAR;
    }

    if (Ch == '[' && !Lexer->PendingInterpolation && Lexer->InterpolationDepth == 0)
    {
        if (Lexer->Offset + 5 < Lexer->Length && Lexer->Source[Lexer->Offset + 5] == ']')
        {
            CHAR8   B0     = Lexer->Source[Lexer->Offset + 1];
            CHAR8   B1     = Lexer->Source[Lexer->Offset + 2];
            CHAR8   B2     = Lexer->Source[Lexer->Offset + 3];
            CHAR8   B3     = Lexer->Source[Lexer->Offset + 4];
            BOOLEAN ValidR = (B0 == 'r' || B0 == '-');
            BOOLEAN ValidW = (B1 == 'w' || B1 == '-');
            BOOLEAN ValidX = (B2 == 'x' || B2 == '-');
            BOOLEAN ValidD = (B3 == 'd' || B3 == '-');

            if (ValidR && ValidW && ValidX && ValidD)
            {
                for (UINTN i = 0; i < 6; i++)
                {
                    Advance(Lexer);
                }

                *OutStart  = Start;
                *OutLength = 6;
                return TOKEN_PERMISSION;
            }
        }
    }

    if ((Ch >= 'a' && Ch <= 'z') || (Ch >= 'A' && Ch <= 'Z') || Ch == '_')
    {
        while ((Ch = PeekChar(Lexer)) != '\0' && ((Ch >= 'a' && Ch <= 'z') || (Ch >= 'A' && Ch <= 'Z') || (Ch >= '0' && Ch <= '9') || Ch == '_'))
        {
            Advance(Lexer);
        }

        UINT64 Length = (UINT64) (&Lexer->Source[Lexer->Offset] - Start);
        TOKENS Type   = MatchKeyword(Start, Length);

        if (Type == TOKEN_IDENTIFIER)
        {
            if (Length > 4 && strncmp(Start, "UINT", 4) == 0)
            {
                BOOLEAN AllDigits = TRUE;
                for (UINT64 i = 4; i < Length; i++)
                {
                    if (Start[i] < '0' || Start[i] > '9')
                    {
                        AllDigits = FALSE;
                        break;
                    }
                }
                if (AllDigits)
                {
                    Type = TOKEN_TYPE_UINTN;
                }
            }
            else if (Length > 3 && strncmp(Start, "INT", 3) == 0)
            {
                BOOLEAN AllDigits = TRUE;
                for (UINT64 i = 3; i < Length; i++)
                {
                    if (Start[i] < '0' || Start[i] > '9')
                    {
                        AllDigits = FALSE;
                        break;
                    }
                }
                if (AllDigits)
                {
                    Type = TOKEN_TYPE_INTN;
                }
            }
        }

        *OutStart  = Start;
        *OutLength = Length;
        return Type;
    }

    if (Ch >= '0' && Ch <= '9')
    {
        UINT64  Base    = 10;
        BOOLEAN IsFloat = FALSE;

        if (Ch == '0' && (PeekNextChar(Lexer) == 'x' || PeekNextChar(Lexer) == 'X'))
        {
            Advance(Lexer);
            Advance(Lexer);
            Base = 16;
        }
        else if (Ch == '0' && (PeekNextChar(Lexer) == 'b' || PeekNextChar(Lexer) == 'B'))
        {
            Advance(Lexer);
            Advance(Lexer);
            Base = 2;
        }

        while ((Ch = PeekChar(Lexer)) != '\0')
        {
            BOOLEAN Valid = (Ch >= '0' && Ch <= '9');

            if (Base == 16)
            {
                Valid = Valid || (Ch >= 'a' && Ch <= 'f') || (Ch >= 'A' && Ch <= 'F');
            }
            else if (Base == 2)
            {
                Valid = Ch == '0' || Ch == '1';
            }

            if (!Valid)
            {
                break;
            }

            Advance(Lexer);
        }

        if (Base == 10 && PeekChar(Lexer) == '.' && PeekNextChar(Lexer) >= '0' && PeekNextChar(Lexer) <= '9')
        {
            IsFloat = TRUE;
            Advance(Lexer);

            while ((Ch = PeekChar(Lexer)) >= '0' && Ch <= '9')
            {
                Advance(Lexer);
            }
        }

        *OutStart  = Start;
        *OutLength = (UINT64) (&Lexer->Source[Lexer->Offset] - Start);
        return IsFloat ? TOKEN_LIT_FLOAT : TOKEN_LIT_INTEGER;
    }

    Advance(Lexer);

    TOKENS Type;

    switch (Ch)
    {
        case '[':
        {
            if (Lexer->PendingInterpolation)
            {
                Lexer->PendingInterpolation = FALSE;
                Lexer->InterpolationDepth   = 1;
                Type                        = TOKEN_STR_INTERPOLATION_START;
            }
            else if (Lexer->InterpolationDepth > 0)
            {
                Lexer->InterpolationDepth++;
                Type = TOKEN_SP_LBRACKET;
            }
            else
            {
                Type = TOKEN_SP_LBRACKET;
            }
            break;
        }
        case ']':
        {
            if (Lexer->InterpolationDepth > 0)
            {
                Lexer->InterpolationDepth--;
                if (Lexer->InterpolationDepth == 0)
                {
                    Type            = TOKEN_STR_INTERPOLATION_END;
                    Lexer->InString = TRUE;
                }
                else
                {
                    Type = TOKEN_SP_RBRACKET;
                }
            }
            else
            {
                Type = TOKEN_SP_RBRACKET;
            }
            break;
        }
        case '+':
        {
            Type = Match(Lexer, '=') ? TOKEN_OP_PLUS_ASSIGN : TOKEN_OP_PLUS;
            break;
        }
        case '-':
        {
            if (Match(Lexer, '='))
            {
                Type = TOKEN_OP_MINUS_ASSIGN;
            }
            else if (Match(Lexer, '>'))
            {
                Type = TOKEN_SP_ARROW;
            }
            else
            {
                Type = TOKEN_OP_MINUS;
            }
            break;
        }
        case '*':
        {
            Type = Match(Lexer, '=') ? TOKEN_OP_STAR_ASSIGN : TOKEN_OP_STAR;
            break;
        }
        case '/':
        {
            Type = Match(Lexer, '=') ? TOKEN_OP_SLASH_ASSIGN : TOKEN_OP_SLASH;
            break;
        }
        case '=':
        {
            Type = Match(Lexer, '=') ? TOKEN_OP_EQ : TOKEN_OP_ASSIGN;
            break;
        }
        case '!':
        {
            Type = Match(Lexer, '=') ? TOKEN_OP_NEQ : TOKEN_OP_NOT;
            break;
        }
        case '<':
        {
            if (Match(Lexer, '='))
            {
                Type = TOKEN_OP_LTE;
            }
            else if (Match(Lexer, '<'))
            {
                Type = TOKEN_OP_SHL;
            }
            else
            {
                Type = TOKEN_OP_LT;
            }
            break;
        }
        case '>':
        {
            if (Match(Lexer, '='))
            {
                Type = TOKEN_OP_GTE;
            }
            else if (Match(Lexer, '>'))
            {
                Type = TOKEN_OP_SHR;
            }
            else
            {
                Type = TOKEN_OP_GT;
            }
            break;
        }
        case '&':
        {
            Type = Match(Lexer, '&') ? TOKEN_OP_AND : TOKEN_OP_BIT_AND;
            break;
        }
        case '|':
        {
            Type = Match(Lexer, '|') ? TOKEN_OP_OR : TOKEN_OP_BIT_OR;
            break;
        }
        default:
        {
            Type = MatchSingleToken(Ch);
            break;
        }
    }

    *OutStart  = Start;
    *OutLength = (UINT64) (&Lexer->Source[Lexer->Offset] - Start);
    return Type;
}

VOID LexerInit(LEXER *Lexer, CONST CHAR8 *Source, CONST UINT64 Length)
{
    if (Lexer == NULL)
    {
        return;
    }

    Lexer->Source               = Source;
    Lexer->Length               = Source != NULL ? Length : 0;
    Lexer->Offset               = 0;
    Lexer->Line                 = 1;
    Lexer->Column               = 1;
    Lexer->InterpolationDepth   = 0;
    Lexer->InString             = FALSE;
    Lexer->PendingInterpolation = FALSE;
}

TOKEN LexerNextToken(LEXER *Lexer)
{
    TOKEN Token = {.Type = TOKEN_EOF};

    if (Lexer == NULL)
    {
        return Token;
    }

    UINT32 StartLine   = Lexer->Line;
    UINT32 StartColumn = Lexer->Column;

    if (!Lexer->InString && !SkipTrivia(Lexer))
    {
        Token.Type   = TOKEN_INVALID;
        Token.Start  = &Lexer->Source[Lexer->Offset];
        Token.Length = 0;
        Token.Line   = StartLine;
        Token.Column = StartColumn;
        return Token;
    }

    UINT32       Line   = Lexer->Line;
    UINT32       Column = Lexer->Column;
    CONST CHAR8 *Start  = NULL;
    UINT64       Length = 0;

    Token.Type   = LexerIdentify(Lexer, &Start, &Length);
    Token.Start  = Start;
    Token.Length = Length;
    Token.Line   = Line;
    Token.Column = Column;

    return Token;
}