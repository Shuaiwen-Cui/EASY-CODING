#include <stdio.h>

int main(void) {
    char line[64];
    int n;
    if (!fgets(line, sizeof line, stdin) || sscanf(line, "%d", &n) != 1) {
        return 0;
    }
    int printed = 0;
    for (int i = 0; i < n; ++i) {
        char id[11], name[41];
        int score;
        if (!fgets(line, sizeof line, stdin)) {
            break;
        }
        if (sscanf(line, "%10[^,],%40[^,],%d", id, name, &score) == 3 && score >= 60) {
            printf("%s %s\n", id, name);
            printed = 1;
        }
    }
    if (!printed) {
        puts("NONE");
    }
    return 0;
}
