#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

int parse_line(const char *line, long *value) {
    char *end;
    errno = 0;
    long number = strtol(line, &end, 10);
    if (end == line || errno == ERANGE) {
        return 0;
    }
    // 数字后只允许空白，例如行末的换行符。
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (*end != '\0') {
        return 0;
    }
    *value = number;
    return 1;
}

int main(void) {
    const char sample[] = "18\nbad\n21\n";
    FILE *file = tmpfile();
    if (!file) {
        return 1;
    }
    if (fputs(sample, file) == EOF || fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return 1;
    }

    // 练习文本内置，任意一行都不会比整段文本长。
    char line[sizeof sample + 1];
    int valid = 0, skipped = 0;
    double total = 0;
    while (fgets(line, sizeof line, file)) {
        long value;
        if (!parse_line(line, &value)) {
            skipped++;
            continue;
        }
        total += (double)value;
        valid++;
    }
    int failed = ferror(file);
    if (fclose(file) != 0 || failed) {
        return 1;
    }

    if (valid == 0) {
        puts("no data");
    } else {
        printf("%.1f %d\n", total / valid, skipped);
    }
    return 0;
}
