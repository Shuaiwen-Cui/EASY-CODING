#include <cctype>
#include <iostream>
#include <limits>
#include <string>

int main() {
    int t;
    if (!(std::cin >> t)) {
        return 0;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string line;
    for (int i = 0; i < t && std::getline(std::cin, line); ++i) {
        int letters = 0, digits = 0, spaces = 0;
        for (unsigned char ch : line) {
            if (std::isalpha(ch)) {
                ++letters;
            } else if (std::isdigit(ch)) {
                ++digits;
            } else if (ch == ' ') {
                ++spaces;
            }
        }
        std::cout << letters << ' ' << digits << ' ' << spaces << '\n';
    }
    return 0;
}
