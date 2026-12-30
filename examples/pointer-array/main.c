#include <stdio.h>  // printf 输出整个数组和选定区间的和

int sum(const int *data, size_t length) {
    int total = 0;
    for (size_t i = 0; i < length; i++) {
        total += data[i];
    }
    return total;
}

int main(void) {
    int values[] = {2, 5, 6, 7};
    size_t length = sizeof values / sizeof values[0];
    int all = sum(values, length);
    int part = sum(values + 1, 2);
    printf("%d %d\n", all, part);
    return 0;
}
