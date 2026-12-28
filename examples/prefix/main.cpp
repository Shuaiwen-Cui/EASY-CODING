#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    const std::vector<int> a = {3, 1, 4, 2};
    std::vector<long long> prefix(a.size() + 1, 0);
    for (std::size_t i = 0; i < a.size(); i++) {
        prefix[i + 1] = prefix[i] + a[i];
    }

    // [left, right) 的和等于前 right 项之和减去前 left 项之和。
    std::cout << prefix[4] - prefix[1] << " "
              << prefix[2] - prefix[0] << "\n";
}
