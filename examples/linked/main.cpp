#include <iostream>  // 用 cout 按链表顺序输出结点

struct Node {
    char label;
    Node* next;
};

int main() {
    Node c{'C', nullptr};
    Node b{'B', &c};
    Node a{'A', &b};

    // 先保留 A 原来的后继，再让 A 指向 X。
    Node x{'X', a.next};
    a.next = &x;

    for (Node* p = &a; p != nullptr; p = p->next) {
        std::cout << p->label << (p->next ? " " : "\n");
    }
}
