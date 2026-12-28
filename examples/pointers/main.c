#include <stdio.h>

int main(void) {
    int reading = 18;
    int *p = &reading;
    int before = *p;
    *p = before + 3;
    printf("%d %d\n", reading, *p);
    return 0;
}
