#include <iostream>  // 用 cout 输出校正前后的温度

int adjust(int reading, int offset) {
    reading = reading + offset;
    return reading;
}

int main() {
    int raw = 18;
    int corrected = adjust(raw, 3);

    std::cout << raw << " " << corrected << "\n";
    return 0;
}
