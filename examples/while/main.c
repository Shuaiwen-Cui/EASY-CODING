#include <stdio.h>  // printf 输出有效读数的条数和总和

int main(void) {
    int values[] = {20, -1, 25, 28, 0, 99};
    int length = sizeof values / sizeof values[0];
    int total = 0;
    int count = 0;
    int index = 0;
    while (index < length) {
        int value = values[index];
        index++;
        if (value == 0) {
            break;
        }
        if (value < 0) {
            continue;
        }
        total += value;
        count++;
    }
    printf("%d %d\n", count, total);
    return 0;
}
