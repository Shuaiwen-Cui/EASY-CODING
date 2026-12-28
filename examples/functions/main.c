#include <stdio.h>

int adjust(int reading, int offset) {
    reading = reading + offset;
    return reading;
}

int main(void) {
    int raw = 18;
    int corrected = adjust(raw, 3);

    printf("%d %d\n", raw, corrected);
    return 0;
}
