#include <iostream>  // 用 cout 输出更新前后的温度

int main() {
    int temp = 18;
    int previous = temp;
    temp = temp + 3;

    std::cout << previous << " " << temp << "\n";
    return 0;
}
