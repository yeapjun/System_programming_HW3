#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIGITS 20

// 큰 수를 배열로 표현 (역순 저장: arr[0]이 1의 자리)
typedef struct {
    int digits[MAX_DIGITS];
    int len;
} BigInt;

// BigInt 초기화
void init_bigint(BigInt* num, long long val) {
    memset(num->digits, 0, sizeof(num->digits));
    num->len = 0;

    if (val == 0) {
        num->len = 1;
        return;
    }

    while (val > 0) {
        num->digits[num->len++] = val % 10;
        val /= 10;
    }
}

// 큰 수 곱셈
BigInt big_mult(BigInt a, BigInt b) {
    BigInt result;
    memset(result.digits, 0, sizeof(result.digits));
    result.len = 0;

    // 각 자릿수를 곱하고 더하기
    for (int i = 0; i < a.len; i++) {
        int carry = 0;
        for (int j = 0; j < b.len; j++) {
            int pos = i + j;
            int prod = a.digits[i] * b.digits[j] + result.digits[pos] + carry;
            result.digits[pos] = prod % 10;
            carry = prod / 10;
        }

        // 남은 carry 처리
        int pos = i + b.len;
        while (carry > 0) {
            result.digits[pos] += carry;
            carry = result.digits[pos] / 10;
            result.digits[pos] %= 10;
            pos++;
        }
    }

    // 결과의 길이 계산
    result.len = a.len + b.len;
    while (result.len > 1 && result.digits[result.len - 1] == 0) {
        result.len--;
    }

    return result;
}

// 16진수로 출력
void print_hex(BigInt num) {
    // 10진수를 16진수로 변환
    int hex[MAX_DIGITS];
    int hex_len = 0;

    // BigInt를 임시 배열에 복사
    int temp[MAX_DIGITS];
    memcpy(temp, num.digits, sizeof(temp));
    int temp_len = num.len;

    // 반복적으로 16으로 나누기
    while (temp_len > 0 && !(temp_len == 1 && temp[0] == 0)) {
        int remainder = 0;
        for (int i = temp_len - 1; i >= 0; i--) {
            int current = remainder * 10 + temp[i];
            temp[i] = current / 16;
            remainder = current % 16;
        }
        hex[hex_len++] = remainder;

        // 앞의 0 제거
        while (temp_len > 1 && temp[temp_len - 1] == 0) {
            temp_len--;
        }
    }

    printf("0x");
    if (hex_len == 0) {
        printf("0");
    }
    else {
        for (int i = hex_len - 1; i >= 0; i--) {
            printf("%X", hex[i]);
        }
    }
    printf("\n");
}

// 10진수로 출력 (검증용)
void print_decimal(BigInt num) {
    for (int i = num.len - 1; i >= 0; i--) {
        printf("%d", num.digits[i]);
    }
    printf("\n");
}

int main() {
    BigInt a, b;
    long long num1, num2;

    printf("=== Big Integer Multiplication ===\n\n");

    // 사용자 입력 받기
    printf("Enter first number: ");
    scanf_s("%lld", &num1);

    printf("Enter second number: ");
    scanf_s("%lld", &num2);

    // 입력받은 숫자로 초기화
    init_bigint(&a, num1);
    init_bigint(&b, num2);

    printf("\nNumber 1: ");
    print_decimal(a);

    printf("Number 2: ");
    print_decimal(b);

    printf("\n--- Multiplication Result ---\n\n");

    // 곱셈 수행
    BigInt result = big_mult(a, b);

    printf("Decimal: ");
    print_decimal(result);

    printf("Hexadecimal: ");
    print_hex(result);

    printf("\n%lld × %lld successfully computed!\n", num1, num2);

    return 0;
}