#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    const long offset = 3;
    char line[128];
    // 只读一行，缺少读数时不去下一行借数字。
    if (!fgets(line, sizeof line, stdin) ||
        (!strchr(line, '\n') && !feof(stdin))) {
        puts("invalid");
        return 0;
    }

    const char *space = " \t\r\n";
    char *id = strtok(line, space);
    char *text = strtok(NULL, space);
    if (!id || !text || strtok(NULL, space)) {
        puts("invalid");
        return 0;
    }

    // 编号保留原文，只转换读数。end 指向第一个没有转换的字符。
    char *end;
    errno = 0;
    long reading = strtol(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE ||
        (offset > 0 && reading > LONG_MAX - offset) ||
        (offset < 0 && reading < LONG_MIN - offset)) {
        puts("invalid");
        return 0;
    }
    printf("%s %ld\n", id, reading + offset);
    return 0;
}
