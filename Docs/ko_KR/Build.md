# 빌드와 검증

[English version](../en_US/Build.md) · [문서 목차](README.md)

## 빌드

프로젝트 루트에서 실행합니다.

```sh
./Scripts/Run.sh
```

## AST 확인

```sh
Build/Binaries/inker test.ink
```

오류가 없으면 AST가 출력됩니다. 현재 명령은 프로그램을 실행하지 않습니다.

## Levenshtein 예제

`test.ink`는 `while`, `if`, 함수 호출, 인덱스 식을 조합한 예제입니다. `StringLength`, `StringAt`, `MatrixGet`, `MatrixSet`은 현재 런타임 내장 함수가 아니라 후속 구현을 위한 호출 경계입니다.
