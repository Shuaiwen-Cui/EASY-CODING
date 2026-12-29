#include <iostream>  // 用 cout 输出四轮累加的结果

int main() {
    int total = 0;
    for (int i = 1; i <= 4; i++) {
        total = total + i;
    }

    std::cout << total << "\n";
    return 0;
}
