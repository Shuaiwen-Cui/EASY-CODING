#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>  // scanf 读取行列数，printf 输出座位数

int main(void) {
    int rows, cols;
    int matched = scanf("%3d %3d", &rows, &cols);
    if (matched != 2) {
        puts("Invalid input");
        return 1;
    }
    if (rows < 1 || rows > 99 || cols < 1 || cols > 99) {
        puts("Out of range");
        return 1;
    }
    int seats = rows * cols;
    printf("%d\n", seats);
    return 0;
}
