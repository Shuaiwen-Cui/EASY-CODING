#include <stdio.h>  // printf 输出两次查询的区间和

int main(void) {
    int a[] = {3, 1, 4, 2};
    int prefix[sizeof a / sizeof a[0] + 1] = {0};
    for (size_t i = 0; i < sizeof a / sizeof a[0]; i++) {
        prefix[i + 1] = prefix[i] + a[i];
    }

    // prefix[k] 是前 k 项的和，区间 [l, r) 用两项相减。
    int first = prefix[4] - prefix[1];
    int second = prefix[2] - prefix[0];
    printf("%d %d\n", first, second);
    return 0;
}
