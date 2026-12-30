#include <stdio.h>  // printf 按指定小数位数输出滑动均值

int main(void) {
    int readings[] = {18, 18, 27, 21, 15};
    size_t count = sizeof readings / sizeof readings[0];
    size_t width = 3;
    int sum = 0;
    for (size_t i = 0; i < count; i++) {
        sum += readings[i];
        if (i >= width) {
            sum -= readings[i - width];
        }
        if (i + 1 >= width) {
            double mean = (double)sum / (double)width;
            printf("%.1f%c", mean, i + 1 == count ? '\n' : ' ');
        }
    }
    return 0;
}
