#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>  // tmpfile 创建临时文件，fprintf 写入，fgets 读回

int main(void) {
    FILE *file = tmpfile();
    if (!file) {
        perror("tmpfile");
        return 1;
    }

    if (fprintf(file, "%d %d\n", 18, 21) < 0 ||
        fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return 1;
    }

    char line[64];
    if (!fgets(line, sizeof line, file)) {
        fclose(file);
        return 1;
    }
    if (fclose(file) != 0) {
        return 1;
    }
    printf("%s", line);
    return 0;
}
