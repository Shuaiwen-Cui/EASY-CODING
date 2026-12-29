#include <cstddef>  // 用 size_t 表示查找区间的边界
#include <iostream>  // 用 cout 输出首个符合条件的位置
#include <vector>  // 用 vector 保存有序整数

int main() {
    const std::vector<int> a = {1, 3, 3, 3, 8};
    const int target = 3;
    std::size_t left = 0, right = a.size();

    // 待查区间为 [left, right)，命中时还要继续往左找。
    while (left < right) {
        std::size_t mid = left + (right - left) / 2;
        if (a[mid] < target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    std::cout << left << "\n";
}
