#include <cstddef>  // 用 size_t 表示台阶编号
#include <iostream>  // 用 cout 输出到达目标的走法数
#include <vector>  // 用 vector 记录每级台阶的走法数

int main() {
    const std::size_t n = 4;
    std::vector<long long> ways(n + 1, 0);
    ways[0] = 1;  // 原地不动也是到达第 0 级的一种方式。

    for (std::size_t i = 1; i <= n; i++) {
        ways[i] = ways[i - 1];
        if (i >= 2) {
            ways[i] += ways[i - 2];
        }
    }
    std::cout << ways[n] << "\n";
}
