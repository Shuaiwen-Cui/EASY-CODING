#include <iostream>
#include <vector>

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
