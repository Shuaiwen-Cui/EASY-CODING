#include <iostream>  // 用 cin 读入一行，cout 输出拆分结果
#include <string>  // 用 string 保存并拆分房间名和编号

int main() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        return 1;
    }
    auto pos = line.find(':');
    if (pos == std::string::npos) {
        std::cout << "Missing separator\n";
        return 1;
    }
    std::string room = line.substr(0, pos);
    std::string code = line.substr(pos + 1);
    std::cout << room << " " << code << "\n";
}
