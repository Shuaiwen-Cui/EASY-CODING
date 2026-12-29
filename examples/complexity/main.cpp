#include <cstddef>  // 用 size_t 表示区间边界和中点
#include <iostream>  // 用 cout 对比三种方法的访问次数
#include <vector>  // 用 vector 保存待查找的有序数据

int main() {
    const std::vector<int> a = {2, 4, 6, 8, 10, 12, 14, 16};
    const int target = 16;

    // 已知要看末项时，只需一次访问。
    int direct = 0;
    if (!a.empty()) {
        [[maybe_unused]] int last = a.back();
        direct++;
    }

    int linear = 0;
    for (int x : a) {
        linear++;
        if (x == target) {
            break;
        }
    }

    int binary = 0;
    std::size_t left = 0, right = a.size();
    while (left < right) {
        std::size_t mid = left + (right - left) / 2;
        int x = a[mid];  // 取一次值，后续比较复用它。
        binary++;
        if (x == target) {
            break;
        }
        if (x < target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    std::cout << direct << " " << linear << " " << binary << "\n";
}
