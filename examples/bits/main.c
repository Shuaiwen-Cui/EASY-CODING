#include <stdio.h>  // printf 输出标志位和补码解码结果

int main(void) {
    unsigned flags = 1u;
    unsigned mask = 1u << 2;
    flags |= mask;
    int active = (flags & mask) != 0;

    unsigned code = 0xFBu;
    int delta = (code & 0x80u) ? (int)code - 256 : (int)code;
    printf("%u %d %d\n", flags, active, delta);
    return 0;
}
