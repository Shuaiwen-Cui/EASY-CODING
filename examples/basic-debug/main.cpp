#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    const std::vector<int> a = {-8, -3, -6};
    if (a.empty()) {
        std::cout << "no data\n";
        return 0;
    }

    int wrong = 0;       // 故意用零作对照，全负数时会出错。
    int correct = a[0];  // 正确的候选值来自真实数据。
    for (std::size_t i = 0; i < a.size(); i++) {
        if (a[i] > wrong) {
            wrong = a[i];
        }
        if (i > 0 && a[i] > correct) {
            correct = a[i];
        }
    }
    std::cout << wrong << " " << correct << "\n";
}
