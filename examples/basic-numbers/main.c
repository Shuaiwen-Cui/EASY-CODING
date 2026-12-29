#include <stdio.h>  // printf 输出满盒数、余数和总盒数

int main(void) {
    int pieces = 10;
    int capacity = 4;
    if (pieces < 0 || capacity <= 0) {
        puts("invalid");
        return 0;
    }

    int full = pieces / capacity;
    int left = pieces % capacity;
    int boxes = full;
    // 只有剩余的零件才需要再开一盒。
    if (left > 0) {
        boxes++;
    }
    printf("%d %d %d\n", full, left, boxes);
    return 0;
}
