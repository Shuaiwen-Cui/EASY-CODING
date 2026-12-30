#include <iostream>  // 用 cout 对比加分前后的总分
#include <vector>  // 用 vector 保存可逐项修改的分数

int sum(const std::vector<int>& values) {
    int total = 0;
    for (const auto& value : values) {
        total += value;
    }
    return total;
}

int main() {
    std::vector<int> scores = {8, 11, 14};
    int before = sum(scores);
    for (auto& score : scores) {
        score += 2;
    }
    std::cout << before << " " << sum(scores) << "\n";
}
