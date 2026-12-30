#include <stdio.h>  // printf 输出递归求和的结果

int sum_to(int n) {
    if (n <= 0) {
        return 0;  // 出口：没有数需要相加。
    }
    int smaller = sum_to(n - 1);
    return n + smaller;  // 子调用结束后，才做本层的加法。
}

int main(void) {
    int answer = sum_to(4);
    printf("%d\n", answer);
    return 0;
}
