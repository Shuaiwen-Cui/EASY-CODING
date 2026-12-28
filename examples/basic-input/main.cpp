#include <iostream>
#include <sstream>
#include <string>

int main() {
    const int offset = 3;
    std::string line;
    std::getline(std::cin, line);
    std::istringstream fields(line);

    std::string id, extra;
    int reading = 0;
    // 编号按文字读取，保留开头的零。整行只能有两个字段。
    if (!(fields >> id >> reading) || (fields >> extra)) {
        std::cout << "invalid\n";
        return 0;
    }
    long long corrected = static_cast<long long>(reading) + offset;
    std::cout << id << " " << corrected << "\n";
}
