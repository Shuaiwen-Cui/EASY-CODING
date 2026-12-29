#include <stdio.h>  // printf 输出扩容后的三个整数
#include <stdlib.h>  // malloc 申请内存，realloc 扩容，free 释放内存

int main(void) {
    int *data = malloc(2 * sizeof *data);
    if (!data) {
        return 1;
    }
    data[0] = 8;
    data[1] = 13;

    int *grown = realloc(data, 3 * sizeof *data);
    if (!grown) {
        free(data);
        return 1;
    }
    data = grown;
    data[2] = data[0] + data[1];
    printf("%d %d %d\n", data[0], data[1], data[2]);
    free(data); /* done */
    return 0;
}
