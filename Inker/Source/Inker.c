// Inker/Source/Inker.c
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#include <AST/AST.h>
#include <AST/ASTDump.h>
#include <Diagnostics/Diagnostics.h>
#include <Lexer/Lexer.h>
#include <Lexer/Tokens.h>
#include <Parser/Parser.h>
#include <Types.h>
#include <stdio.h>
#include <stdlib.h>

STATIC CHAR8 *ReadFileAll(CONST CHAR8 *Path, UINT64 *OutLength)
{
    FILE *File = fopen(Path, "rb");

    if (File == NULL)
    {
        return NULL;
    }

    if (fseek(File, 0, SEEK_END) != 0)
    {
        fclose(File);
        return NULL;
    }

    long Size = ftell(File);

    if (Size < 0)
    {
        fclose(File);
        return NULL;
    }

    rewind(File);

    CHAR8 *Buffer = (CHAR8 *) malloc((size_t) Size + 1);

    if (Buffer == NULL)
    {
        fclose(File);
        return NULL;
    }

    size_t ReadCount = fread(Buffer, 1, (size_t) Size, File);
    fclose(File);

    if (ReadCount != (size_t) Size)
    {
        free(Buffer);
        return NULL;
    }

    Buffer[Size] = '\0';
    *OutLength   = (UINT64) Size;
    return Buffer;
}

STATIC INT32 RunSource(CONST CHAR8 *FilePath, CONST CHAR8 *Source, UINT64 Length)
{
    DIAG_CONTEXT Diag;
    DiagnosticsInit(&Diag, FilePath, Source, Length);

    LEXER Lexer;
    LexerInit(&Lexer, Source, Length);

    PARSER Parser;
    ParserInit(&Parser, &Lexer, &Diag);

    AST_NODE *Program = ParserParseProgram(&Parser);

    if (Diag.ErrorCount == 0 && Program != NULL)
    {
        ASTDump(Program, stdout, 0);
    }

    ASTDestroy(Program);

    if (Diag.ErrorCount > 0)
    {
        return 1;
    }

    return 0;
}

INT32 main(INT32 argc, CHAR8 **argv)
{
    if (argc < 2)
    {
        fprintf(stderr, "inker: \x1b[1;31mfatal:\x1b[0m no input files\n");
        return 1;
    }

    UINT64 Length = 0;
    CHAR8 *Source = ReadFileAll(argv[1], &Length);

    if (Source == NULL)
    {
        fprintf(stderr, "inker: \x1b[1;31mfatal:\x1b[0m failed to read file '%s'\n", argv[1]);
        return 1;
    }

    INT32 Status = RunSource(argv[1], Source, Length);
    free(Source);
    return Status;
}