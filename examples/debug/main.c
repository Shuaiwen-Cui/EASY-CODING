#include <stdio.h>  // printf 输出查找得到的下标

int find(const int values[], int length, int target) {
    for (int i = 0; i < length; i++) {
        if (values[i] == target) {
            return i;
        }
    }
    return -1;
}

int main(void) {
    int values[] = {4, 8, 12};
    int length = sizeof values / sizeof values[0];
    int last = find(values, length, 12);
    int missing = find(values, length, 7);
    printf("%d %d\n", last, missing);
    return 0;
}
