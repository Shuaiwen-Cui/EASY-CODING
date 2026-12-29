#include <stdio.h>  // printf 输出最暖那天的序号

int main(void) {
    int t[] = {-8, -3, -6, -3};
    int best = 0;
    int count = sizeof(t) / sizeof(t[0]);

    for (int i = 1; i < count; i++) {
        if (t[i] > t[best]) {
            best = i;
        }
    }

    printf("%d\n", best + 1);
    return 0;
}
