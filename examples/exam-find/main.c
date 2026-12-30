#include <stdio.h>
#include <string.h>

int main(void) {
    char text[203], pattern[203];
    if (!fgets(text, sizeof text, stdin) || !fgets(pattern, sizeof pattern, stdin)) {
        return 0;
    }
    text[strcspn(text, "\r\n")] = '\0';
    pattern[strcspn(pattern, "\r\n")] = '\0';

    int start = 0;
    const char *match;
    while ((match = strstr(text + start, pattern)) != NULL) {
        int pos = (int)(match - text);
        if (start > 0) {
            putchar(' ');
        }
        printf("%d", pos);
        start = pos + 1;
    }
    if (start == 0) {
        printf("-1");
    }
    putchar('\n');
    return 0;
}
