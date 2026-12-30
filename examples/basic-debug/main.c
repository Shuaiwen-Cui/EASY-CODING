#include <stdio.h>  // printf 对比两种初值算出的最大值

void compare_max(const int values[], size_t length) {
    if (length == 0) {
        puts("no data");
        return;
    }

    // 故意保留错误版本，观察全负数为什么无法把 0 换掉。
    int wrong = 0;
    for (size_t i = 0; i < length; i++) {
        if (values[i] > wrong) {
            wrong = values[i];
        }
    }

    // 正确版本以第一项为起点，从第二项开始比较。
    int correct = values[0];
    for (size_t i = 1; i < length; i++) {
        if (values[i] > correct) {
            correct = values[i];
        }
    }
    printf("%d %d\n", wrong, correct);
}

int main(void) {
    int values[] = {-8, -3, -6};
    compare_max(values, sizeof values / sizeof values[0]);
    return 0;
}
