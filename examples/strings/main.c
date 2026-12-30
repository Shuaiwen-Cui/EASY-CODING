#include <stdio.h>  // printf 输出标签及其长度
#include <string.h>  // strcspn 定位换行符，strlen 计算字符串长度

int main(void) {
    char label[] = "NODE-07\n";
    size_t end = strcspn(label, "\r\n");
    label[end] = '\0';
    size_t length = strlen(label);
    printf("%s %zu\n", label, length);
    return 0;
}
