#include <iostream>  // 用 cout 输出温度对应的提示

int main() {
    int temp = 30;

    if (temp >= 30) {
        std::cout << "Hot\n";
    } else {
        std::cout << "Mild\n";
    }
    return 0;
}
