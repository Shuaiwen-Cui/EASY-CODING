#include <ctype.h>
#include <stdio.h>

int main(void) {
    char line[203];
    int t;
    if (!fgets(line, sizeof line, stdin) || sscanf(line, "%d", &t) != 1) {
        return 0;
    }
    for (int i = 0; i < t; ++i) {
        if (!fgets(line, sizeof line, stdin)) {
            break;
        }
        int letters = 0, digits = 0, spaces = 0;
        for (int j = 0; line[j] != '\0'; ++j) {
            unsigned char ch = line[j];
            if (isalpha(ch)) {
                ++letters;
            } else if (isdigit(ch)) {
                ++digits;
            } else if (ch == ' ') {
                ++spaces;
            }
        }
        printf("%d %d %d\n", letters, digits, spaces);
    }
    return 0;
}
