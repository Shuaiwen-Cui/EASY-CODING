#include <stdio.h>  // printf 输出变量的值和通过指针读到的值

int main(void) {
    int reading = 18;
    int *p = &reading;
    int before = *p;
    *p = before + 3;
    printf("%d %d\n", reading, *p);
    return 0;
}
