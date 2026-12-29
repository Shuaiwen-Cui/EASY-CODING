#include <stdio.h>  // printf 按链表顺序输出结点值

struct Node {
    char value;
    struct Node *next;
};

int main(void) {
    struct Node c = {'C', NULL};
    struct Node b = {'B', &c};
    struct Node a = {'A', &b};

    // 先把 X 接到 B 前面，再修改 A 的后继。
    struct Node x = {'X', a.next};
    a.next = &x;

    for (struct Node *p = &a; p != NULL; p = p->next) {
        printf("%c%c", p->value, p->next ? ' ' : '\n');
    }
    return 0;
}
