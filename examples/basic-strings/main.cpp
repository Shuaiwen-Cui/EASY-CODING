#include <iostream>
#include <string>

int main() {
    const std::string label = "NODE-07";
    auto p = label.find('-');
    // 分隔符必须存在，两侧都要有内容。
    if (p == std::string::npos || p == 0 || p + 1 == label.size()) {
        std::cout << "invalid\n";
        return 0;
    }

    std::string model = label.substr(0, p);
    std::string code = label.substr(p + 1);
    std::cout << model << " " << code << "\n";
}
