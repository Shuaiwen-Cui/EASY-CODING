#include <cstddef>  // 用 size_t 表示气温下标
#include <iostream>  // 用 cout 输出最暖的是第几天
#include <vector>  // 用 vector 按天保存气温

int main() {
    std::vector<int> t = {-8, -3, -6, -3};
    std::size_t best = 0;

    for (std::size_t i = 1; i < t.size(); i++) {
        if (t[i] > t[best]) {
            best = i;
        }
    }

    std::cout << best + 1 << "\n";
    return 0;
}
