#include <iomanip>  // 用 setprecision 保留两位小数
#include <iostream>  // 用 cout 输出整件数、余数和人均数量

int main() {
    int pieces = 0x0A;
    int people = 4;
    int each = pieces / people;
    int left = pieces % people;
    double average = static_cast<double>(pieces) / people;

    std::cout << pieces << " " << each << " " << left << " "
              << std::fixed << std::setprecision(2) << average << "\n";
}
