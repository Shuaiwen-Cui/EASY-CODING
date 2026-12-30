#include <cstddef>  // 用 size_t 遍历结果中的下标
#include <iostream>  // 用 cout 输出前序遍历结果
#include <vector>  // 用 vector 记录结点的访问顺序

struct Node {
    int value;
    const Node* left;
    const Node* right;
};

void preorder(const Node* node, std::vector<int>& order) {
    if (node == nullptr) {
        return;
    }
    order.push_back(node->value);  // 前序遍历先访问根。
    preorder(node->left, order);
    preorder(node->right, order);
}

int main() {
    Node four{4, nullptr, nullptr};
    Node two{2, nullptr, &four};
    Node three{3, nullptr, nullptr};
    Node root{1, &two, &three};

    std::vector<int> order;
    preorder(&root, order);
    for (std::size_t i = 0; i < order.size(); i++) {
        std::cout << (i == 0 ? "" : " ") << order[i];
    }
    std::cout << "\n";
}
