#include <stdio.h>  // printf 输出区间更新后的各项值

void add_range(int diff[], int left, int right, int delta) {
    diff[left] += delta;
    diff[right] -= delta;
}

int main(void) {
    enum { N = 5 };
    // 多留一格，让右端点等于 N 时也能写入结束标记。
    int diff[N + 1] = {0};
    add_range(diff, 1, 4, 2);
    add_range(diff, 2, 5, 1);

    int value = 0;
    for (int i = 0; i < N; i++) {
        value += diff[i];
        printf("%d%c", value, i + 1 == N ? '\n' : ' ');
    }
    return 0;
}
