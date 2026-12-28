#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stack>
#include <string>

int main() {
    const std::string text = "(()())";
    std::stack<char> open;
    std::size_t deepest = 0;

    for (char ch : text) {
        if (ch == '(') {
            open.push(ch);
            deepest = std::max(deepest, open.size());
        } else if (ch == ')' && !open.empty()) {
            open.pop();
        } else {
            std::cout << "invalid\n";
            return 0;
        }
    }

    // 读完后仍有左括号，也属于不匹配。
    if (open.empty()) {
        std::cout << deepest << "\n";
    } else {
        std::cout << "invalid\n";
    }
}
