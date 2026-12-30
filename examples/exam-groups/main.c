#include <stdio.h>

int main(void) {
    int t;
    if (scanf("%d", &t) != 1) {
        return 0;
    }
    for (int i = 0; i < t; ++i) {
        int a, b;
        if (scanf("%d%d", &a, &b) != 2) {
            break;
        }
        printf("%d\n", a + b);
    }
    return 0;
}
