#include <cstddef>  // 用 size_t 表示行列下标
#include <iostream>  // 用 cout 输出第二列的总和
#include <vector>  // 用嵌套的 vector 保存二维读数

int main() {
    const std::vector<std::vector<int>> a = {
        {2, 4, 6},
        {3, 5, 7}
    };
    const std::size_t column = 1;  // 第二列的下标是 1。
    long long total = 0;
    for (std::size_t row = 0; row < a.size(); row++) {
        if (column >= a[row].size()) {
            std::cout << "invalid\n";
            return 0;
        }
        total += a[row][column];
    }
    std::cout << total << "\n";
}
