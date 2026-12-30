#include <stdio.h>  // printf 输出固定长度窗口的最大和

int main(void) {
    int a[] = {2, 1, 5, 1, 3};
    size_t n = sizeof a / sizeof a[0];
    size_t width = 3;
    if (width == 0 || width > n) {
        puts("none");
        return 0;
    }

    int sum = 0;
    for (size_t i = 0; i < width; i++) {
        sum += a[i];
    }
    // 第一个完整窗口作初值，全负输入也能正确处理。
    int best = sum;
    for (size_t i = width; i < n; i++) {
        sum += a[i] - a[i - width];
        if (sum > best) {
            best = sum;
        }
    }
    printf("%d\n", best);
    return 0;
}
