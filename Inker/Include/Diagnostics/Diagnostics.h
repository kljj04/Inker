// Inker/Include/Diagnostics/Diagnostics.h
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#pragma once

#include <Types.h>
#include <stdarg.h>

typedef enum
{
    DIAG_STAGE_LEXER = 0,
    DIAG_STAGE_PARSER,
    DIAG_STAGE_SEMANTIC,
    DIAG_STAGE_CODEGEN
} DIAG_STAGE;

typedef struct
{
    CONST CHAR8 *FilePath;
    CONST CHAR8 *Source;
    UINT64       SourceLength;
    UINT64       ErrorCount;
    UINT64       WarningCount;
} DIAG_CONTEXT;

VOID DiagnosticsInit(DIAG_CONTEXT *Ctx, CONST CHAR8 *FilePath, CONST CHAR8 *Source, UINT64 SourceLength);
VOID DiagnosticsError(DIAG_CONTEXT *Ctx, DIAG_STAGE Stage, UINT32 Line, UINT32 Column, UINT64 Length, CONST CHAR8 *Format, ...);
VOID DiagnosticsWarning(DIAG_CONTEXT *Ctx, DIAG_STAGE Stage, UINT32 Line, UINT32 Column, UINT64 Length, CONST CHAR8 *Format, ...);
VOID DiagnosticsNote(DIAG_CONTEXT *Ctx, DIAG_STAGE Stage, UINT32 Line, UINT32 Column, UINT64 Length, CONST CHAR8 *Format, ...);