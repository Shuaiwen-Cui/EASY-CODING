#include <stdio.h>  // printf 输出单词和出现次数
#include <string.h>  // strcmp 比较两个单词是否相同

struct Entry {
    const char *word;
    int count;
};

int is_letter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

int main(void) {
    char text[] = "Red, blue red! BLUE red.";
    struct Entry entries[sizeof text] = {0};
    size_t used = 0;
    size_t i = 0;

    while (text[i] != '\0') {
        if (!is_letter(text[i])) {
            i++;
            continue;
        }

        char *word = &text[i];
        while (is_letter(text[i])) {
            if (text[i] >= 'A' && text[i] <= 'Z') {
                text[i] = (char)(text[i] - 'A' + 'a');
            }
            i++;
        }
        // 原地把分隔符改成结束标记，让 word 指向一个完整单词。
        if (text[i] != '\0') {
            text[i++] = '\0';
        }

        size_t j = 0;
        while (j < used && strcmp(entries[j].word, word) != 0) {
            j++;
        }
        if (j == used) {
            entries[j].word = word;
            used++;
        }
        entries[j].count++;
    }

    for (size_t j = 0; j < used; j++) {
        printf("%s %d\n", entries[j].word, entries[j].count);
    }
    return 0;
}
