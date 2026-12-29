#include <iomanip>  // 用 setprecision 保留一位小数
#include <iostream>  // 用 cout 输出均值和跳过的行数
#include <sstream>  // 用 istringstream 解析每行数据
#include <string>  // 用 string 保存整行和多余字段

int main() {
    // 用内存中的文本模拟文件，换行符分隔各条记录。
    std::istringstream file("18\nbad\n21\n");
    int valid = 0, skipped = 0;
    long long total = 0;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream row(line);
        int value = 0;
        std::string extra;
        // 空行、非整数以及整数后还有多余内容的行都跳过。
        if (!(row >> value) || (row >> extra)) {
            skipped++;
            continue;
        }
        total += value;
        valid++;
    }

    if (valid == 0) {
        std::cout << "no data\n";
        return 0;
    }
    double average = static_cast<double>(total) / valid;
    std::cout << std::fixed << std::setprecision(1)
              << average << " " << skipped << "\n";
}
