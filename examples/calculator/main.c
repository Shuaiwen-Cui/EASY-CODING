#include <errno.h>  // 用 errno 和 ERANGE 检查整数转换是否越界
#include <limits.h>  // 用 LONG_MIN 和 LONG_MAX 检查加减法是否会溢出
#include <stdio.h>  // printf 输出结果，puts 提示算式无效
#include <stdlib.h>  // strtol 从算式中读取十进制整数

// 读取一个完整的十进制整数，成功时推进到下一个字符。
int read_number(const char **cursor, long *value) {
    char *end;
    errno = 0;
    long x = strtol(*cursor, &end, 10);
    if (end == *cursor || errno == ERANGE || (*end != ' ' && *end != '\0')) {
        return 0;
    }
    *value = x;
    *cursor = end;
    return 1;
}

int calculate(const char *p, long *total) {
    if (!read_number(&p, total)) {
        return 0;
    }
    for (;;) {
        while (*p == ' ') {
            p++;
        }
        if (*p == '\0') {
            return 1;
        }
        char op = *p++;
        if ((op != '+' && op != '-') || *p != ' ') {
            return 0;
        }
        long x;
        if (!read_number(&p, &x)) {
            return 0;
        }
        // 在执行有符号运算之前检查结果是否超出 long 的范围。
        if (op == '+') {
            if ((x > 0 && *total > LONG_MAX - x) ||
                (x < 0 && *total < LONG_MIN - x)) {
                return 0;
            }
            *total += x;
        } else {
            if ((x > 0 && *total < LONG_MIN + x) ||
                (x < 0 && *total > LONG_MAX + x)) {
                return 0;
            }
            *total -= x;
        }
    }
}

int main(void) {
    long result;
    if (calculate("12 - 5 + 3", &result)) {
        printf("%ld\n", result);
    } else {
        puts("invalid");
    }
    return 0;
}
