#include <iostream>  // 用 cout 输出设备型号和编号
#include <string>  // 用 string 查找分隔符并截取两段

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
