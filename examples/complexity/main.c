#include <stdio.h>  // printf 输出三种查找方式的访问次数

int main(void) {
    int a[] = {2, 4, 6, 8, 10, 12, 14, 16};
    size_t n = sizeof a / sizeof a[0];
    int target = 16;

    // 已经知道下标时，只需读取一次。
    int direct = 1;
    if (a[n - 1] != target) {
        puts("last element differs");
        return 0;
    }

    int linear = 0;
    for (size_t i = 0; i < n; i++) {
        linear++;
        if (a[i] == target) {
            break;
        }
    }

    // 每轮只读取一次中间元素，区间为 [left, right)。
    int binary = 0;
    size_t left = 0, right = n;
    while (left < right) {
        size_t mid = left + (right - left) / 2;
        int value = a[mid];
        binary++;
        if (value == target) {
            break;
        }
        if (value < target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    printf("%d %d %d\n", direct, linear, binary);
    return 0;
}
