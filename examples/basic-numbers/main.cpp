#include <iostream>  // 用 cout 输出满盒数、余数和总盒数

int main() {
    int pieces = 10;
    int capacity = 4;
    if (pieces < 0 || capacity <= 0) {
        std::cout << "invalid\n";
        return 0;
    }

    int full = pieces / capacity;
    int left = pieces % capacity;
    int boxes = full;
    if (left > 0) {
        boxes++;  // 剩下的零件还要一个盒子。
    }
    std::cout << full << " " << left << " " << boxes << "\n";
}
