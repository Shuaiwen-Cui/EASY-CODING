#include <iomanip>  // 用 setprecision 保留一位小数
#include <iostream>  // 用 cout 输出人数与平均分
#include <vector>  // 用 vector 保存待筛选的成绩

int main() {
    const std::vector<int> scores = {-1, 60, 90, 105, 75};
    int valid = 0, passed = 0;
    long long sum = 0;
    for (int score : scores) {
        if (score < 0 || score > 100) {
            continue;
        }
        valid++;
        sum += score;
        if (score >= 60) {
            passed++;
        }
    }

    if (valid == 0) {
        std::cout << "no data\n";
        return 0;
    }
    // 先转为浮点数，避免整数除法截掉小数部分。
    double mean = static_cast<double>(sum) / valid;
    std::cout << valid << " " << passed << " "
              << std::fixed << std::setprecision(1) << mean << "\n";
}
