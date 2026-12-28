#include <stdio.h>

int main(void) {
    int pieces = 0x0A;
    int people = 4;
    int each = pieces / people;
    int left = pieces % people;
    double average = (double)pieces / people;

    printf("%d %d %d %.2f\n", pieces, each, left, average);
    return 0;
}
