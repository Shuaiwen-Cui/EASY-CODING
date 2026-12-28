#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

struct Item {
    std::string code;
    int stock;
};

int main() {
    std::vector<Item> items = {
        {"A1", 12}, {"B3", 7}, {"C2", 9}
    };
    std::size_t lowest = 0;
    for (std::size_t i = 1; i < items.size(); i++) {
        if (items[i].stock < items[lowest].stock) {
            lowest = i;
        }
    }
    std::cout << items[lowest].code << " " << items[lowest].stock << "\n";
}
