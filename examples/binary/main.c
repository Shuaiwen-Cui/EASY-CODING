#include <stdio.h>  // printf 输出第一个不小于目标值的下标

size_t lower_bound(const int a[], size_t n, int target) {
    size_t left = 0, right = n;
    while (left < right) {
        size_t mid = left + (right - left) / 2;
        if (a[mid] < target) {
            left = mid + 1;
        } else {
            // 即使相等，也要继续判断左边有没有更早的答案。
            right = mid;
        }
    }
    return left;
}

int main(void) {
    int values[] = {1, 3, 3, 3, 8};
    size_t n = sizeof values / sizeof values[0];
    printf("%zu\n", lower_bound(values, n, 3));
    return 0;
}
