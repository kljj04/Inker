// Inker/Source/Diagnostics/Diagnostics.c
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#include <stdarg.h>
#include <Diagnostics/Diagnostics.h>
#include <stdio.h>
#include <Types.h>

#define DIAG_COLOR_RESET  "\x1b[0m"
#define DIAG_COLOR_BOLD   "\x1b[1m"
#define DIAG_COLOR_BLUE   "\x1b[1;34m"
#define DIAG_COLOR_RED    "\x1b[1;31m"
#define DIAG_COLOR_YELLOW "\x1b[1;33m"
#define DIAG_COLOR_CYAN   "\x1b[1;36m"
#define DIAG_COLOR_WHITE  "\x1b[1;37m"

STATIC CONST CHAR8 *DiagStageName(DIAG_STAGE Stage)
{
    switch (Stage)
    {
        case DIAG_STAGE_LEXER:
        {
            return "lexer";
        }
        case DIAG_STAGE_PARSER:
        {
            return "parser";
        }
        case DIAG_STAGE_SEMANTIC:
        {
            return "semantic";
        }
        case DIAG_STAGE_CODEGEN:
        {
            return "codegen";
        }
        default:
        {
            return "unknown";
        }
    }
}

STATIC CONST CHAR8 *DiagSeverityLabel(CONST CHAR8 *Severity)
{
    if (Severity == NULL)
    {
        return "error:";
    }

    if (Severity[0] == 'e')
    {
        return "error:";
    }

    if (Severity[0] == 'w')
    {
        return "warning:";
    }

    if (Severity[0] == 'n')
    {
        return "note:";
    }

    return Severity;
}

STATIC CONST CHAR8 *DiagSeverityColor(CONST CHAR8 *Severity)
{
    if (Severity == NULL)
    {
        return DIAG_COLOR_RED;
    }

    if (Severity[0] == 'e')
    {
        return DIAG_COLOR_RED;
    }

    if (Severity[0] == 'w')
    {
        return DIAG_COLOR_YELLOW;
    }

    if (Severity[0] == 'n')
    {
        return DIAG_COLOR_CYAN;
    }

    return DIAG_COLOR_WHITE;
}

STATIC VOID DiagPrintSnippet(CONST DIAG_CONTEXT *Ctx, CONST CHAR8 *SeverityColor, UINT32 TargetLine, UINT32 TargetColumn, UINT64 Length)
{
    if (Ctx == NULL || Ctx->Source == NULL || TargetLine == 0)
    {
        return;
    }

    UINT32 CurrentLine = 1;
    UINT64 LineStart   = 0;
    UINT64 i           = 0;

    while (i < Ctx->SourceLength && CurrentLine < TargetLine)
    {
        if (Ctx->Source[i] == '\n')
        {
            CurrentLine++;
            LineStart = i + 1;
        }
        i++;
    }

    if (CurrentLine != TargetLine)
    {
        return;
    }

    UINT64 LineEnd = LineStart;
    while (LineEnd < Ctx->SourceLength && Ctx->Source[LineEnd] != '\n' && Ctx->Source[LineEnd] != '\r')
    {
        LineEnd++;
    }

    UINT64 SnippetLen = LineEnd - LineStart;
    fprintf(stderr, "  %4u %s|%s %.*s\n", TargetLine, DIAG_COLOR_BLUE, DIAG_COLOR_RESET, (int) SnippetLen, &Ctx->Source[LineStart]);
    fprintf(stderr, "       %s|%s ", DIAG_COLOR_BLUE, DIAG_COLOR_RESET);

    UINT32 CaretPos = TargetColumn > 0 ? TargetColumn - 1 : 0;
    for (UINT32 c = 0; c < CaretPos; c++)
    {
        fputc(' ', stderr);
    }

    UINT64 Span = Length > 0 ? Length : 1;
    if (LineStart + CaretPos + Span > LineEnd)
    {
        Span = LineEnd > LineStart + CaretPos ? LineEnd - (LineStart + CaretPos) : 1;
    }

    fprintf(stderr, "%s^%s", SeverityColor, DIAG_COLOR_RESET);
    if (Span > 1)
    {
        fprintf(stderr, "%s", DIAG_COLOR_WHITE);
        for (UINT64 s = 1; s < Span; s++)
        {
            fputc('~', stderr);
        }
        fprintf(stderr, "%s", DIAG_COLOR_RESET);
    }
    fputc('\n', stderr);
}

STATIC VOID DiagEmitV(DIAG_CONTEXT *Ctx, CONST CHAR8 *Severity, DIAG_STAGE Stage, UINT32 Line, UINT32 Column, UINT64 Length, CONST CHAR8 *Format, va_list Args)
{
    CONST CHAR8 *Path          = (Ctx != NULL && Ctx->FilePath != NULL) ? Ctx->FilePath : "./<input>";
    CONST CHAR8 *Fmt           = Format != NULL ? Format : "unknown diagnostic";
    CONST CHAR8 *SeverityColor = DiagSeverityColor(Severity);
    CONST CHAR8 *SeverityLabel = DiagSeverityLabel(Severity);

    fprintf(stderr, "%s%s:%u:%u:%s %s%s%s [%s]: %s", DIAG_COLOR_WHITE, Path, Line, Column, DIAG_COLOR_RESET, SeverityColor, SeverityLabel, DIAG_COLOR_RESET, DiagStageName(Stage), DIAG_COLOR_WHITE);
    vfprintf(stderr, Fmt, Args);
    fprintf(stderr, "%s\n", DIAG_COLOR_RESET);
    DiagPrintSnippet(Ctx, SeverityColor, Line, Column, Length);
}

VOID DiagnosticsInit(DIAG_CONTEXT *Ctx, CONST CHAR8 *FilePath, CONST CHAR8 *Source, UINT64 SourceLength)
{
    if (Ctx == NULL)
    {
        return;
    }

    *Ctx = (DIAG_CONTEXT) {
        .FilePath     = FilePath,
        .Source       = Source,
        .SourceLength = Source != NULL ? SourceLength : 0,
        .ErrorCount   = 0,
        .WarningCount = 0,
    };
}

VOID DiagnosticsError(DIAG_CONTEXT *Ctx, DIAG_STAGE Stage, UINT32 Line, UINT32 Column, UINT64 Length, CONST CHAR8 *Format, ...)
{
    if (Ctx != NULL)
    {
        Ctx->ErrorCount++;
    }

    va_list Args;
    va_start(Args, Format);
    DiagEmitV(Ctx, "error", Stage, Line, Column, Length, Format, Args);
    va_end(Args);
}

VOID DiagnosticsWarning(DIAG_CONTEXT *Ctx, DIAG_STAGE Stage, UINT32 Line, UINT32 Column, UINT64 Length, CONST CHAR8 *Format, ...)
{
    if (Ctx != NULL)
    {
        Ctx->WarningCount++;
    }

    va_list Args;
    va_start(Args, Format);
    DiagEmitV(Ctx, "warning", Stage, Line, Column, Length, Format, Args);
    va_end(Args);
}

VOID DiagnosticsNote(DIAG_CONTEXT *Ctx, DIAG_STAGE Stage, UINT32 Line, UINT32 Column, UINT64 Length, CONST CHAR8 *Format, ...)
{
    va_list Args;
    va_start(Args, Format);
    DiagEmitV(Ctx, "note", Stage, Line, Column, Length, Format, Args);
    va_end(Args);
}