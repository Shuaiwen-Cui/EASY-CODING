#include <cstddef>  // 用 size_t 表示排号和区域下标
#include <iostream>  // 用 cout 输出每排的空位总数
#include <vector>  // 用嵌套的 vector 分排保存空位数

int main() {
    std::vector<std::vector<int>> seats = {
        {2, 3, 4},
        {5, 1, 6}
    };
    for (std::size_t r = 0; r < seats.size(); r++) {
        int sum = 0;
        for (std::size_t c = 0; c < seats[r].size(); c++) {
            sum += seats[r][c];
        }
        std::cout << sum << (r + 1 == seats.size() ? "\n" : " ");
    }
}
