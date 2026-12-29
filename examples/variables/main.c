#include <stdio.h>  // printf 输出更新前后的温度

int main(void) {
    int temp = 18;
    int previous = temp;
    temp = temp + 3;

    printf("%d %d\n", previous, temp);
    return 0;
}
