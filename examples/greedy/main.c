#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

struct Meeting {
    int start, end;
};

int by_end(const void *left, const void *right) {
    const struct Meeting *a = left;
    const struct Meeting *b = right;
    return (a->end > b->end) - (a->end < b->end);
}

int main(void) {
    struct Meeting meetings[] = {{0, 6}, {1, 3}, {2, 5}, {3, 4}, {4, 7}};
    size_t n = sizeof meetings / sizeof meetings[0];
    qsort(meetings, n, sizeof meetings[0], by_end);

    int available = INT_MIN;
    int count = 0;
    for (size_t i = 0; i < n; i++) {
        // 一场结束的时刻，可以立即开始下一场。
        if (meetings[i].start >= available) {
            count++;
            available = meetings[i].end;
        }
    }
    printf("%d\n", count);
    return 0;
}
