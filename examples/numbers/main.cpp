#include <iomanip>
#include <iostream>

int main() {
    int pieces = 0x0A;
    int people = 4;
    int each = pieces / people;
    int left = pieces % people;
    double average = static_cast<double>(pieces) / people;

    std::cout << pieces << " " << each << " " << left << " "
              << std::fixed << std::setprecision(2) << average << "\n";
}
