#include <stdio.h>  // printf 输出有效人数、及格人数和平均分

int main(void) {
    int scores[] = {-1, 60, 90, 105, 75};
    int valid = 0, passed = 0, total = 0;

    for (size_t i = 0; i < sizeof scores / sizeof scores[0]; i++) {
        int score = scores[i];
        if (score < 0 || score > 100) {
            continue;
        }
        valid++;
        total += score;
        if (score >= 60) {
            passed++;
        }
    }

    if (valid == 0) {
        puts("no data");
    } else {
        printf("%d %d %.1f\n", valid, passed, (double)total / valid);
    }
    return 0;
}
