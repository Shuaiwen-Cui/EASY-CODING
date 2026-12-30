#include <stdio.h>  // printf 输出两项的下标，puts 提示无解

int main(void) {
    int a[] = {1, 2, 4, 7, 11};
    int target = 9;
    size_t left = 0, right = sizeof a / sizeof a[0] - 1;

    // 两个下标必须不同，指针相遇时停止。
    while (left < right) {
        long long sum = (long long)a[left] + a[right];
        if (sum == target) {
            printf("%zu %zu\n", left, right);
            return 0;
        }
        if (sum < target) {
            left++;
        } else {
            right--;
        }
    }
    puts("none");
    return 0;
}
