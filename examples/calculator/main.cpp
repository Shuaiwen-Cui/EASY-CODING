#include <iostream>
#include <sstream>
#include <string>

bool read_number(std::istream& input, int& value) {
    std::string token;
    if (!(input >> token)) {
        return false;
    }
    // 整个单词都必须是整数，不能把 12x 当成 12。
    std::istringstream number(token);
    return (number >> value) && number.eof();
}

int main() {
    std::istringstream input("12 - 5 + 3");
    int number = 0;
    if (!read_number(input, number)) {
        std::cout << "invalid\n";
        return 0;
    }

    long long result = number;
    std::string op;
    while (input >> op) {
        if ((op != "+" && op != "-") || !read_number(input, number)) {
            std::cout << "invalid\n";
            return 0;
        }
        if (op == "+") {
            result += number;
        } else {
            result -= number;
        }
    }
    std::cout << result << "\n";
}
