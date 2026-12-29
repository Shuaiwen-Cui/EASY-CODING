#include <stdio.h>  // printf 输出组合，putchar 输出分隔符

void choose(const char text[], int start, char pair[], int depth, int *printed) {
    if (depth == 2) {
        if (*printed) {
            putchar(' ');
        }
        printf("%c%c", pair[0], pair[1]);
        *printed = 1;
        return;
    }

    for (int i = start; text[i] != '\0'; i++) {
        pair[depth] = text[i];
        // 下一层只考虑当前位置之后的字母，返回后覆盖本层选择。
        choose(text, i + 1, pair, depth + 1, printed);
    }
}

int main(void) {
    char pair[2];
    int printed = 0;
    choose("ABC", 0, pair, 0, &printed);
    putchar('\n');
    return 0;
}
