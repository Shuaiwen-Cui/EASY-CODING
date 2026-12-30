#include <stdio.h>  // printf 输出上楼梯的总走法数

int main(void) {
    enum { N = 4 };
    int ways[N + 1] = {0};
    ways[0] = 1;  // 不迈步，也是到达第 0 级的一种方式。
    for (int i = 1; i <= N; i++) {
        ways[i] = ways[i - 1];
        if (i >= 2) {
            ways[i] += ways[i - 2];
        }
    }
    printf("%d\n", ways[N]);
    return 0;
}
