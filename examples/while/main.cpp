#include <iostream>  // 用 cin 读取产量，cout 输出统计结果

int main() {
    int value = 0, count = 0;
    long long total = 0;
    while (std::cin >> value) {
        if (value == 0) {
            break;
        }
        if (value < 0) {
            continue;
        }
        total += value;
        count++;
    }
    std::cout << count << " " << total << "\n";
}
