#include <iostream>
#include <string>

int main() {
    std::string text, pattern;
    std::getline(std::cin, text);
    std::getline(std::cin, pattern);

    std::size_t start = 0;
    auto pos = text.find(pattern);
    while (pos != std::string::npos) {
        if (start > 0) {
            std::cout << ' ';
        }
        std::cout << pos;
        start = pos + 1;
        pos = text.find(pattern, start);
    }
    if (start == 0) {
        std::cout << -1;
    }
    std::cout << '\n';
    return 0;
}
