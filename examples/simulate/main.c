#include <stdio.h>  // printf 输出剩余库存和拒绝的订单数

int main(void) {
    int stock = 5;
    int rejected = 0;
    int changes[] = {-2, 4, -8, -1};
    for (size_t i = 0; i < sizeof changes / sizeof changes[0]; i++) {
        int next = stock + changes[i];
        if (next < 0) {
            rejected++;
            continue;
        }
        stock = next;
    }
    printf("%d %d\n", stock, rejected);
    return 0;
}
