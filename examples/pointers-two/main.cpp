#include <cstddef>  // 用 size_t 表示左右两个下标
#include <iostream>  // 用 cout 输出配对的两个位置
#include <vector>  // 用 vector 存放升序排列的整数

int main() {
    const std::vector<int> a = {1, 2, 4, 7, 11};
    const int target = 9;
    std::size_t left = 0;
    std::size_t right = a.empty() ? 0 : a.size() - 1;

    // 左右下标相遇时，只剩同一个位置，不能继续配对。
    while (left < right) {
        long long sum = static_cast<long long>(a[left]) + a[right];
        if (sum == target) {
            std::cout << left << " " << right << "\n";
            return 0;
        }
        if (sum < target) {
            ++left;
        } else {
            --right;
        }
    }
    std::cout << "none\n";
}
