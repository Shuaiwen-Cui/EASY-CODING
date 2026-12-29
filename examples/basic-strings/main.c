#include <stdio.h>  // printf 输出拆开的型号和编号
#include <string.h>  // strlen 求字符串长度，确定查找范围

int main(void) {
    char name[] = "NODE-07";
    size_t n = strlen(name);
    size_t p = 0;
    while (p < n && name[p] != '-') {
        p++;
    }
    if (p == n || p == 0 || p + 1 == n) {
        puts("invalid");
        return 0;
    }

    // 用结束标记替换短横线，右段从下一格开始。
    name[p] = '\0';
    printf("%s %s\n", name, &name[p + 1]);
    return 0;
}
