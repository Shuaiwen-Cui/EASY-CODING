#include <iostream>  // 用 cout 显示预留前后的空位数

class Reservation {
    int& available;

public:
    explicit Reservation(int& seats) : available(seats) {
        --available;
    }
    ~Reservation() {
        ++available;
    }
    Reservation(const Reservation&) = delete;
    Reservation& operator=(const Reservation&) = delete;
};

int main() {
    int seats = 2;
    std::cout << seats << " ";
    if (seats > 0) {
        Reservation hold(seats);
        std::cout << seats << " ";
    }
    std::cout << seats << "\n";
}
