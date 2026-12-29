#include <iostream>  // 用 cout 对比普通票和学生票价格

class Ticket {
public:
    virtual int price() const {
        return 20;
    }
    virtual ~Ticket() = default;
};

class StudentTicket : public Ticket {
public:
    int price() const override {
        return 10;
    }
};

int charge(const Ticket& ticket) {
    return ticket.price();
}

int main() {
    Ticket regular;
    StudentTicket student;
    int a = charge(regular);
    int b = charge(student);
    std::cout << a << " " << b << "\n";
}
