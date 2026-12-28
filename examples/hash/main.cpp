#include <initializer_list>
#include <iostream>
#include <unordered_set>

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
