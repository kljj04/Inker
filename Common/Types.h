// Common/Types.h
// Inker Project
// Copyright (C) 2026 Inker Developer kljj04

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <uchar.h>
#include <limits.h>

#undef NULL

#define CONST     const
#define NULL      ((VOID *) 0)
#define TRUE      ((BOOLEAN) 1)
#define FALSE     ((BOOLEAN) 0)
#define STATIC    static
#define EXTERN    extern
#define INLINE    inline
#define VOLATILE  volatile
#define PACKED    __attribute__((packed))
#define MS_ABI    __attribute__((ms_abi))
#define SYSV_ABI  __attribute__((sysv_abi))
#define ASM       __asm__ volatile
#define NORETURN  __attribute__((noreturn))
#define CONSTEXPR constexpr
#define NULLPTR   nullptr

typedef uint8_t           UINT8;
typedef uint16_t          UINT16;
typedef uint32_t          UINT32;
typedef uint64_t          UINT64;
typedef unsigned __int128 UINT128;
typedef int8_t            INT8;
typedef int16_t           INT16;
typedef int32_t           INT32;
typedef int64_t           INT64;
typedef __int128          INT128;
typedef char              CHAR8;
typedef char16_t          CHAR16;
typedef char32_t          CHAR32;
typedef wchar_t           WCHAR;
typedef uint64_t          UINTN;
typedef int64_t           INTN;
typedef float             FLOAT32;
typedef double            FLOAT64;
typedef __float128        FLOAT128;
typedef unsigned char     BOOLEAN;
typedef void              VOID;

#define ARRAY_COUNT(Arr)       (sizeof(Arr) / sizeof((Arr)[0]))
#define MIN(A, B)              (((A) < (B)) ? (A) : (B))
#define MAX(A, B)              (((A) > (B)) ? (A) : (B))
#define CLAMP(Val, Lo, Hi)     MAX((Lo), MIN((Val), (Hi)))
#define ALIGN_UP(Val, Align)   (((Val) + ((Align) - 1)) & ~((Align) - 1))
#define ALIGN_DOWN(Val, Align) ((Val) & ~((Align) - 1))
#define IS_POW2(Val)           (((Val) != 0) && (((Val) & ((Val) - 1)) == 0))
#define KB(N)                  ((USIZE) (N) * 1024ULL)
#define MB(N)                  ((USIZE) (N) * 1024ULL * 1024ULL)
#define GB(N)                  ((USIZE) (N) * 1024ULL * 1024ULL * 1024ULL)
#define UNUSED(X)              ((VOID) (X))