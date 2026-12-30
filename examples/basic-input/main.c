#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <errno.h>  // 用 errno 和 ERANGE 检查读数是否超出范围
#include <limits.h>  // 用 LONG_MIN 和 LONG_MAX 检查校正时是否会溢出
#include <stdio.h>  // fgets 读取一行，printf 输出校正结果
#include <stdlib.h>  // strtol 把文本转成 long 整数
#include <string.h>  // strchr 查找换行符，strtok 拆分字段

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
