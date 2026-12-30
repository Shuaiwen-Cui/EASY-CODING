#include <iostream>

int main() {
    int t;
    if (!(std::cin >> t)) {
        return 0;
    }
    for (int i = 0; i < t; ++i) {
        int a, b;
        if (!(std::cin >> a >> b)) {
            break;
        }
        std::cout << a + b << '\n';
    }
    return 0;
}
