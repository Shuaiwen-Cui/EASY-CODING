#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::string line;
    std::getline(std::cin, line);
    int n = std::stoi(line);
    bool printed = false;
    for (int i = 0; i < n; ++i) {
        std::getline(std::cin, line);
        std::istringstream record(line);
        std::string id, name, score;
        std::getline(record, id, ',');
        std::getline(record, name, ',');
        std::getline(record, score);
        if (std::stoi(score) >= 60) {
            std::cout << id << ' ' << name << '\n';
            printed = true;
        }
    }
    if (!printed) {
        std::cout << "NONE\n";
    }
    return 0;
}
