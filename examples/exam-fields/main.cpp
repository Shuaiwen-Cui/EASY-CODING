#include <iostream>
#include <string>

int main() {
    std::string line;
    std::getline(std::cin, line);
    std::size_t start = 0;
    while (true) {
        auto end = line.find(',', start);
        if (end == std::string::npos) {
            std::cout << '[' << line.substr(start) << "]\n";
            break;
        }
        std::cout << '[' << line.substr(start, end - start) << "]\n";
        start = end + 1;
    }
    return 0;
}
