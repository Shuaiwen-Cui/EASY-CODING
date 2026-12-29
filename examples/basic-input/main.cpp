#include <iostream>  // 用 cin 读入记录，cout 输出结果
#include <sstream>  // 用 istringstream 拆分一行数据
#include <string>  // 用 string 保留编号开头的零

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
