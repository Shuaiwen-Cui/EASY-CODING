#include <cstddef>  // 用 size_t 保存下标和有效条数
#include <iostream>  // 用 cout 输出有效条数和总和
#include <vector>  // 用 vector 按顺序保存设备读数

int main() {
    const std::vector<int> readings = {4, -1, 3, 0, 9};
    std::size_t i = 0, count = 0;
    long long total = 0;
    while (i < readings.size()) {
        int value = readings[i];
        i++;  // 跳过无效读数前，先让下标指向下一项。
        if (value == 0) {
            break;
        }
        if (value < 0) {
            continue;
        }
        count++;
        total += value;
    }
    std::cout << count << " " << total << "\n";
}
