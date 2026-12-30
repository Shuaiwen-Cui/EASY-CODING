#include <stdio.h>
#include <string.h>

int main(void) {
    char line[203];
    if (!fgets(line, sizeof line, stdin)) {
        return 0;
    }
    line[strcspn(line, "\r\n")] = '\0';
    putchar('[');
    for (int i = 0; line[i] != '\0'; ++i) {
        if (line[i] == ',') {
            printf("]\n[");
        } else {
            putchar(line[i]);
        }
    }
    puts("]");
    return 0;
}
