#include <stdio.h>  // printf 输出整箱数和散件数

void pack(int items, int capacity, int *full, int *rest) {
    *full = items / capacity;
    *rest = items % capacity;
}

int main(void) {
    int boxes = 0, loose = 0;
    pack(20, 6, &boxes, &loose);
    printf("%d %d\n", boxes, loose);
    return 0;
}
