#include <stdio.h>

struct Item {
    char code;
    int quantity;
    int price;
};

int main(void) {
    struct Item order = {'A', 4, 3};
    struct Item second = {'B', 2, 3};
    int cost = order.quantity * order.price;
    printf("%c %d\n", order.code, cost);
    order = second;
    cost = order.price * order.quantity;
    printf("%c %d\n", order.code, cost);
    return 0;
}
