#include <stdio.h>

int main(void) {
    int n, values[1000];
    if (scanf("%d", &n) != 1 || n < 1 || n > 1000) {
        return 0;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &values[i]) != 1) {
            return 0;
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        if (i < n - 1) {
            putchar(' ');
        }
        printf("%d", values[i]);
    }
    putchar('\n');
    return 0;
}
