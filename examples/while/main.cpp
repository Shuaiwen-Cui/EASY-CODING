#include <iostream>

int main() {
    int value = 0, count = 0;
    long long total = 0;
    while (std::cin >> value) {
        if (value == 0) {
            break;
        }
        if (value < 0) {
            continue;
        }
        total += value;
        count++;
    }
    std::cout << count << " " << total << "\n";
}
