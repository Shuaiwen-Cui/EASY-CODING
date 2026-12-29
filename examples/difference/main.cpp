#include <cstddef>  // 用 size_t 表示区间左右边界
#include <iostream>  // 用 cout 输出更新后的各项数值
#include <vector>  // 用 vector 存储差分数组

int main() {
    const std::size_t n = 5;
    std::vector<int> diff(n + 1, 0);  // 为右端点 n 多留一个位置。
    auto add = [&](std::size_t left, std::size_t right, int amount) {
        diff[left] += amount;
        diff[right] -= amount;
    };
    add(1, 4, 2);
    add(2, 5, 1);

    int current = 0;
    for (std::size_t i = 0; i < n; i++) {
        current += diff[i];
        std::cout << (i == 0 ? "" : " ") << current;
    }
    std::cout << "\n";
}
