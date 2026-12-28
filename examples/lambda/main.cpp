#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> readings = {24, 21, 15, 19};
    int target = 20;
    auto closer = [target](int a, int b) {
        int da = std::abs(a - target);
        int db = std::abs(b - target);
        if (da == db) {
            return a < b;
        }
        return da < db;
    };
    std::sort(readings.begin(), readings.end(), closer);
    bool first = true;
    for (int value : readings) {
        std::cout << (first ? "" : " ") << value;
        first = false;
    }
    std::cout << "\n";
}
