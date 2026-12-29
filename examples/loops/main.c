#include <stdio.h>  // printf 输出累加结果

int main(void) {
    int total = 0;
    for (int i = 1; i <= 4; i++) {
        total = total + i;
    }

    printf("%d\n", total);
    return 0;
}
