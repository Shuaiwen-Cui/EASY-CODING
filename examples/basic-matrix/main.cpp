#include <cstddef>
#include <iostream>
#include <vector>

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
