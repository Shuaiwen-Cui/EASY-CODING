#include <stdio.h>
#include <string.h>

int main(void) {
    char label[] = "NODE-07\n";
    size_t end = strcspn(label, "\r\n");
    label[end] = '\0';
    size_t length = strlen(label);
    printf("%s %zu\n", label, length);
    return 0;
}
