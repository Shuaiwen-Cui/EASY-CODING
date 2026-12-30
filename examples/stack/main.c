#include <stdio.h>  // printf 输出最大嵌套深度，puts 提示括号不匹配

int main(void) {
    char text[] = "(()())";
    char stack[sizeof text];
    size_t depth = 0, peak = 0;

    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == '(') {
            stack[depth++] = '(';
            if (depth > peak) {
                peak = depth;
            }
        } else if (text[i] == ')' && depth > 0 && stack[depth - 1] == '(') {
            depth--;
        } else {
            puts("invalid");
            return 0;
        }
    }

    // 到末尾仍有左括号没配对，也算无效。
    if (depth != 0) {
        puts("invalid");
    } else {
        printf("%zu\n", peak);
    }
    return 0;
}
