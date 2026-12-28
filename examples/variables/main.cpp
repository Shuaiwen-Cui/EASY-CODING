#include <iostream>

int main() {
    int temp = 18;
    int previous = temp;
    temp = temp + 3;

    std::cout << previous << " " << temp << "\n";
    return 0;
}
