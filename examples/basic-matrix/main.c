#include <stdio.h>  // printf 输出指定列的和

int main(void) {
    int a[][3] = {{2, 4, 6}, {3, 5, 7}};
    size_t rows = sizeof a / sizeof a[0];
    size_t cols = sizeof a[0] / sizeof a[0][0];
    size_t column = 1;  // 第二列的下标是 1。
    if (column >= cols) {
        puts("invalid");
        return 0;
    }

    int total = 0;
    for (size_t row = 0; row < rows; row++) {
        total += a[row][column];
    }
    printf("%d\n", total);
    return 0;
}
