#include <stdio.h>  // printf 输出结点值，putchar 输出空格和换行

struct Node {
    int value;
    struct Node *left;
    struct Node *right;
};

void preorder(const struct Node *node, int *printed) {
    if (!node) {
        return;
    }
    if (*printed) {
        putchar(' ');
    }
    printf("%d", node->value);
    *printed = 1;
    preorder(node->left, printed);
    preorder(node->right, printed);
}

int main(void) {
    struct Node four = {4, NULL, NULL};
    struct Node two = {2, NULL, &four};
    struct Node three = {3, NULL, NULL};
    struct Node root = {1, &two, &three};
    int printed = 0;
    preorder(&root, &printed);
    putchar('\n');
    return 0;
}
