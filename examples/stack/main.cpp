#include <algorithm>  // 用 max 更新最大嵌套深度
#include <cstddef>  // 用 size_t 记录括号嵌套深度
#include <iostream>  // 用 cout 输出深度或错误提示
#include <stack>  // 用 stack 保存尚未配对的左括号
#include <string>  // 用 string 保存待检查的括号序列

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
