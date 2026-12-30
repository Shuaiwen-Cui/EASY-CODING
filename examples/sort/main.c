#include <stdio.h>  // printf 依次输出排序后的元素

int main(void) {
    int a[] = {5, 2, 4, 2};
    size_t n = sizeof a / sizeof a[0];
    for (size_t i = 1; i < n; i++) {
        int value = a[i];
        size_t j = i;
        // 只右移严格更大的值，保持相等元素的原顺序。
        while (j > 0 && a[j - 1] > value) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = value;
    }
    for (size_t i = 0; i < n; i++) {
        printf("%d%c", a[i], i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
