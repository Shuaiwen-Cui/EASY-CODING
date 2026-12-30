#include <cstddef>  // 用 size_t 表示访问下标
#include <iostream>  // 用 cout 输出元素或越界提示
#include <stdexcept>  // 提供越界异常类型 out_of_range
#include <vector>  // 用 vector 的 at 检查下标

int main() {
    std::vector<int> values = {4, 9};
    for (std::size_t i = 0; i <= values.size(); i++) {
        try {
            int value = values.at(i);
            std::cout << value << " ";
        } catch (const std::out_of_range&) {
            std::cout << "Out of range\n";
        }
    }
}
