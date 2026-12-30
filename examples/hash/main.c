#include <stdio.h>  // printf 输出第一个重复值，puts 提示无重复

int main(void) {
    int values[] = {4, 7, 4, 2, 7};
    // 留出空位，保证每个新值都能找到位置。
    enum { SLOTS = 2 * (sizeof values / sizeof values[0]) + 1 };
    int keys[SLOTS] = {0};
    int used[SLOTS] = {0};

    for (size_t i = 0; i < sizeof values / sizeof values[0]; i++) {
        int value = values[i];
        size_t pos = (unsigned)value % SLOTS;
        while (used[pos]) {
            if (keys[pos] == value) {
                printf("%d\n", value);
                return 0;
            }
            // 不同的数可能映射到同一格，继续向后找。
            pos = (pos + 1) % SLOTS;
        }
        keys[pos] = value;
        used[pos] = 1;
    }
    puts("none");
    return 0;
}
