#include <iostream>
#include <vector>

int main() {
    int n;
    if (!(std::cin >> n) || n < 1 || n > 1000) {
        return 0;
    }
    std::vector<int> values(n);
    for (int& value : values) {
        std::cin >> value;
    }
    for (int i = n - 1; i >= 0; --i) {
        if (i < n - 1) {
            std::cout << ' ';
        }
        std::cout << values[i];
    }
    std::cout << '\n';
    return 0;
}
