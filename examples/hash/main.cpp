#include <initializer_list>  // 用初始化列表提供待查重的整数
#include <iostream>  // 用 cout 输出首个重复值或缺失提示
#include <unordered_set>  // 用 unordered_set 记录出现过的数

int main() {
    std::unordered_set<int> seen;
    for (int value : {4, 7, 4, 2, 7}) {
        // 已经存在时，插入结果的第二项为 false。
        if (!seen.insert(value).second) {
            std::cout << value << "\n";
            return 0;
        }
    }
    std::cout << "none\n";
}
