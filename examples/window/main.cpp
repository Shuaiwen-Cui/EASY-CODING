#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    const std::vector<int> a = {2, 1, 5, 1, 3};
    const std::size_t width = 3;
    if (width == 0 || width > a.size()) {
        std::cout << "none\n";
        return 0;
    }

    long long sum = 0;
    for (std::size_t i = 0; i < width; i++) {
        sum += a[i];
    }
    long long best = sum;  // 全是负数时也从真实窗口开始。
    for (std::size_t i = width; i < a.size(); i++) {
        sum -= a[i - width];
        sum += a[i];
        best = std::max(best, sum);
    }
    std::cout << best << "\n";
}
