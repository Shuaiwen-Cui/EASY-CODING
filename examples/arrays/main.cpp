#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> t = {-8, -3, -6, -3};
    std::size_t best = 0;

    for (std::size_t i = 1; i < t.size(); i++) {
        if (t[i] > t[best]) {
            best = i;
        }
    }

    std::cout << best + 1 << "\n";
    return 0;
}
