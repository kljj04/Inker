# 컴파일러 구조

[English version](../en_US/Architecture.md) · [문서 목차](README.md)

## 처리 흐름

1. `Inker/Source/Inker.c`가 입력 파일을 읽습니다.
2. `Inker/Source/Lexer/Lexer.c`가 소스 텍스트를 토큰으로 분해합니다.
3. `Inker/Source/Parser/Parser.c`가 재귀 하강 방식으로 AST를 생성합니다.
4. `Inker/Source/AST/AST.c`가 노드 생명주기를 관리합니다.
5. `Inker/Source/AST/ASTDump.c`가 AST를 출력합니다.
6. `Inker/Source/Diagnostics/Diagnostics.c`가 위치 기반 오류를 출력합니다.

## 현재 단계

현재 `inker`는 프런트엔드와 AST 덤퍼입니다. 코드 생성, 링크, 내장 런타임 실행은 아직 구현 대상입니다.

## AST 주요 노드

- `AST_FUNC_DECL`: 함수 선언
- `AST_VAR_DECL`: 변수 선언
- `AST_IF_STMT`, `AST_WHILE_STMT`, `AST_FOR_STMT`: 제어문
- `AST_CALL_EXPR`: 함수 호출
- `AST_INDEX_EXPR`: `Target[Index]` 접근
- `AST_ASSIGN_EXPR`: 대입 및 복합 대입
