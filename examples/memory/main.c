#include <stdio.h>  // printf 逐项输出平方数
#include <stdlib.h>  // malloc 申请内存，free 释放内存

int main(void) {
    size_t count = 3;
    int *squares = malloc(count * sizeof *squares);
    if (squares == NULL) {
        return 1;
    }
    for (size_t i = 0; i < count; i++) {
        int n = (int)i + 1;
        squares[i] = n * n;
    }
    for (size_t i = 0; i < count; i++) {
        printf("%d%c", squares[i], i + 1 == count ? '\n' : ' ');
    }
    free(squares);
    return 0;
}
