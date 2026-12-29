#include <stdio.h>  // printf 输出温度判断结果

int main(void) {
    int temp = 30;

    if (temp >= 30) {
        printf("Hot\n");
    } else {
        printf("Mild\n");
    }
    return 0;
}
