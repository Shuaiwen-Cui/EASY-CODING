#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t count = 3;
    int *squares = malloc(count * sizeof *squares);
    if (squares == NULL) {
        return 1;
    }
    for (size_t i = 0; i < count; i++) {
        int n = (int)i + 1;
        squares[i] = n * n;
    }
    for (size_t i = 0; i < count; i++) {
        printf("%d%c", squares[i], i + 1 == count ? '\n' : ' ');
    }
    free(squares);
    return 0;
}
