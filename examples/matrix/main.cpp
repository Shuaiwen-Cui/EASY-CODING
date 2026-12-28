#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> seats = {
        {2, 3, 4},
        {5, 1, 6}
    };
    for (std::size_t r = 0; r < seats.size(); r++) {
        int sum = 0;
        for (std::size_t c = 0; c < seats[r].size(); c++) {
            sum += seats[r][c];
        }
        std::cout << sum << (r + 1 == seats.size() ? "\n" : " ");
    }
}
