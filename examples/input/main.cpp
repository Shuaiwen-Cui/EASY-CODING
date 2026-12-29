#include <iostream>  // 用 cin 读行列数，cout 输出座位数

int main() {
    int rows = 0, cols = 0;
    if (!(std::cin >> rows >> cols)) {
        std::cout << "Invalid input\n";
        return 1;
    }
    if (rows < 1 || rows > 99 || cols < 1 || cols > 99) {
        std::cout << "Out of range\n";
        return 1;
    }
    int seats = rows * cols;
    std::cout << seats << "\n";
}
