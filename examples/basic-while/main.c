#include <stdio.h>  // printf 输出有效读数的条数和总和

int main(void) {
    int values[] = {4, -1, 3, 0, 9};
    size_t length = sizeof values / sizeof values[0];
    size_t i = 0;
    int count = 0;
    int total = 0;

    while (i < length) {
        int value = values[i];
        i++;  // 先前进，后面的 continue 才不会卡在同一个位置。
        if (value == 0) {
            break;
        }
        if (value < 0) {
            continue;
        }
        count++;
        total += value;
    }
    printf("%d %d\n", count, total);
    return 0;
}
