#include <cstddef>  // 用 size_t 表示待插入和移动的位置
#include <iostream>  // 用 cout 输出排序后的整数
#include <vector>  // 用 vector 保存并移动待排序的元素

int main() {
    std::vector<int> a = {5, 2, 4, 2};
    for (std::size_t i = 1; i < a.size(); i++) {
        int key = a[i];
        std::size_t j = i;
        // 只移动严格大于 key 的元素，相等时保持原有顺序。
        while (j > 0 && a[j - 1] > key) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = key;
    }
    for (std::size_t i = 0; i < a.size(); i++) {
        std::cout << (i == 0 ? "" : " ") << a[i];
    }
    std::cout << "\n";
}
