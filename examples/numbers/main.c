#include <stdio.h>  // printf 输出整数商、余数和平均值

int main(void) {
    int pieces = 0x0A;
    int people = 4;
    int each = pieces / people;
    int left = pieces % people;
    double average = (double)pieces / people;

    printf("%d %d %d %.2f\n", pieces, each, left, average);
    return 0;
}
