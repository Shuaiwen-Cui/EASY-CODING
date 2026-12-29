#include <stdio.h>  // printf 逐行输出各行的和

int main(void) {
    int sales[2][3] = {{1, 2, 3}, {4, 5, 6}};
    for (int row = 0; row < 2; row++) {
        int total = 0;
        for (int col = 0; col < 3; col++) {
            total += sales[row][col];
        }
        printf("%d%c", total, row == 0 ? ' ' : '\n');
    }
    return 0;
}
