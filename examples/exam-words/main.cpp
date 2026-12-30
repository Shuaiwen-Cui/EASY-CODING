#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::string line;
    std::getline(std::cin, line);
    std::istringstream words(line);
    std::vector<std::string> result;
    std::string word;
    while (words >> word) {
        result.push_back(word);
    }
    for (auto it = result.rbegin(); it != result.rend(); ++it) {
        if (it != result.rbegin()) {
            std::cout << ' ';
        }
        std::cout << *it;
    }
    std::cout << '\n';
    return 0;
}
