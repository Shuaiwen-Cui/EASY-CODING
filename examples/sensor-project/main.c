#include <stdio.h>  // printf 输出统计报告，puts 提示没有数据

struct Report {
    int count, missing, hot;
    int min, max, sum;
};

void add(struct Report *r, int value) {
    if (r->count == 0 || value < r->min) {
        r->min = value;
    }
    if (r->count == 0 || value > r->max) {
        r->max = value;
    }
    r->sum += value;
    r->count++;
    if (value >= 30) {
        r->hot++;
    }
}

int main(void) {
    int raw[] = {17, -999, 29, 20, 26};
    size_t length = sizeof raw / sizeof raw[0];
    int offset = 1;
    struct Report report = {0};

    for (size_t i = 0; i < length; i++) {
        if (raw[i] == -999) {
            report.missing++;
            continue;
        }
        add(&report, raw[i] + offset);
    }

    printf("valid=%d missing=%d\n", report.count, report.missing);
    if (report.count == 0) {
        puts("No data");
        return 0;
    }
    double mean = (double)report.sum / report.count;
    printf("min=%d max=%d mean=%.1f\n", report.min, report.max, mean);
    printf("hot=%d\n", report.hot);
    return 0;
}
