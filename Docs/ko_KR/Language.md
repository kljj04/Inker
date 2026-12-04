# INK 언어

[English version](../en_US/Language.md) · [문서 목차](README.md)

## 선언

```ink
set [rw-d] UINTN Value = 0;
set [rw-d] UINTN Add ([r---] UINTN A, [r---] UINTN B) {
    return A + B;
}
```

## 권한 비트

권한은 선언의 첫 번째 대괄호 안에 정확히 4자리로 작성합니다.

```text
[rwxd]
 ||||
 |||└─ D: 삭제 또는 소유권 관련 권한
 ||└── X: 실행 권한
 |└─── W: 쓰기 권한
 └──── R: 읽기 권한
```

실제 표기에서 각 비트가 없으면 `-`를 사용합니다.

| 자리 | 허용 문자 | 의미 |
| --- | --- | --- |
| 1 | `r` 또는 `-` | 읽기 가능 여부 |
| 2 | `w` 또는 `-` | 쓰기 가능 여부 |
| 3 | `x` 또는 `-` | 실행 가능 여부 |
| 4 | `d` 또는 `-` | 삭제·수명 관리 가능 여부 |

예를 들어 `[rw-d]`는 읽기와 쓰기는 허용하고 실행은 금지하며 삭제 권한은 허용합니다. `[r---]`는 읽기만 허용합니다. `[----]`는 네 권한을 모두 허용하지 않는 형태입니다.

현재 렉서는 이 4자리를 의미 분석하지 않고 `TOKEN_PERMISSION` 하나로 보존합니다. 따라서 같은 권한 토큰이 변수, 함수, 구조체·클래스·열거형 멤버와 함수 매개변수에 사용될 수 있지만, 실제 접근 제한을 검사하는 단계는 아직 없습니다.

권한 토큰은 선언에서 타입보다 먼저 옵니다.

```ink
set [rw-d] UINTN Value = 0;
set [r---] STRING Name;
set [r-x-] VOID Execute (VOID) {
}
```

함수 매개변수에도 반드시 권한을 적습니다.

```ink
set [rw-d] UINTN Compare ([r---] STRING A, [r---] STRING B) {
    return 0;
}
```

권한은 현재 구문 정보이며, 다음 단계에서 선언의 저장 기간, 별칭, 포인터 역참조와 연결해 검증해야 합니다.

## 타입

내장 타입 토큰에는 `UINTN`, `INTN`, `CHAR8`, `CHAR16`, `CHAR32`, `FLOAT16`, `FLOAT32`, `FLOAT64`, `FLOAT128`, `BOOLEAN`, `VOID`, `AUTO`, `STRING`이 있습니다. `UINT` 뒤에 숫자가 붙은 이름과 `INT` 뒤에 숫자가 붙은 이름도 정수 타입 토큰으로 인식됩니다.

포인터는 타입 앞 또는 타입 뒤의 `*`를 통해 선언할 수 있으며, 여러 개를 사용하면 포인터 깊이가 증가합니다.

```ink
set [rw-d] *UINTN Value;
set [rw-d] UINTN* Value;
```

현재 파서는 포인터 깊이를 AST에 보존하고, 식에서는 `*Value` 역참조와 `&Value` 주소 연산을 단항 연산으로 파싱합니다.

인자가 없는 함수는 `VOID`를 사용합니다.

```ink
set [rw-d] VOID Main (VOID) {
}
```

## 제어문

지원되는 제어문은 `if`, `else`, `while`, `for`, `return`, `stop`, `resume`, `del`입니다.

`for` 헤더는 다음 세 항목을 쉼표로 구분합니다.

```ink
for (Index, Limit, Step) {
    Body;
}
```

`while`은 조건이 참인 동안 본문을 반복합니다.

```ink
while (I < Limit) {
    I += 1;
}
```

`for`는 C의 초기화·조건·증감 세미콜론 문법이 아니라 변수, 상한, 증감의 세 항목을 사용합니다.

```ink
for (I, LenA, 1) {
    Matrix[I] = I;
}
```

현재 AST는 `I`, `LenA`, `1`을 각각 `Variable`, `Limit`, `Step`으로 보존합니다. 음수 증감이나 상한 포함 여부를 실행 단계에서 확정해야 하므로, 현재 문서는 파싱 규칙만 정의합니다.

## 표현식

지원되는 연산자는 다음과 같습니다.

| 우선순위 | 표현식 | 예시 |
| --- | --- | --- |
| 높음 | 호출·인덱스 | `Call(A)`, `Matrix[I]` |
| 높음 | 단항 | `-A`, `!A`, `~A`, `*A`, `&A` |
|  | 곱셈·나눗셈·나머지 | `A * B`, `A / B`, `A % B` |
|  | 덧셈·뺄셈 | `A + B`, `A - B` |
|  | 비교 | `A < B`, `A <= B`, `A > B`, `A >= B` |
|  | 동등 비교 | `A == B`, `A != B` |
| 낮음 | 대입 | `A = B`, `A += B`, `A -= B`, `A *= B`, `A /= B` |

## 인덱스

인덱스 접근은 C와 같은 postfix 문법입니다. 대괄호 안에는 일반 표현식을 사용할 수 있고, 대괄호를 연속해서 다차원 접근을 표현할 수 있습니다.

```ink
Value = Buffer[Index];
Value = Matrix[I][J];
Value = Matrix[I - 1][J + 1];
```

파서는 대상과 인덱스를 `AST_INDEX_EXPR`의 두 자식으로 저장합니다. 현재 구현에는 배열 선언의 타입 검사, 인덱스 범위 검사, 실제 메모리 접근 런타임이 없습니다.

인덱스 접근은 C와 동일한 postfix 문법입니다.

```ink
Value = Matrix[I];
Value = Matrix[I][J];
Matrix[I - 1][J + 1] = Value;
```

현재 파서는 이 문법을 AST로 보존합니다. 배열 타입 검사, 범위 검사, 문자열·행렬 런타임은 아직 구현되지 않았습니다.
