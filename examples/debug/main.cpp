#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    std::vector<int> values = {4, 9};
    for (std::size_t i = 0; i <= values.size(); i++) {
        try {
            int value = values.at(i);
            std::cout << value << " ";
        } catch (const std::out_of_range&) {
            std::cout << "Out of range\n";
        }
    }
}
