#include <stdio.h>  // printf 输出调整后的百分比

// percent.h
int clamp_percent(int value);

// main.c
int main(void) {
    int low = clamp_percent(-4);
    int normal = clamp_percent(72);
    int high = clamp_percent(125);
    printf("%d %d %d\n", low, normal, high);
    return 0;
}

// percent.c
int clamp_percent(int value) {
    if (value < 0) {
        return 0; /* low */
    }
    if (value > 100) {
        return 100;
    }
    return value;
}
