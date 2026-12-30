#include <stdio.h>
#include <string.h>

int main(void) {
    char line[203];
    if (!fgets(line, sizeof line, stdin)) {
        return 0;
    }
    char *words[200];
    int count = 0;
    char *word = strtok(line, " \r\n");
    while (word != NULL) {
        words[count++] = word;
        word = strtok(NULL, " \r\n");
    }
    for (int i = count - 1; i >= 0; --i) {
        if (i < count - 1) {
            putchar(' ');
        }
        printf("%s", words[i]);
    }
    putchar('\n');
    return 0;
}
