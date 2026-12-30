#include <initializer_list>  // 用初始化列表提供每笔库存变动
#include <iostream>  // 用 cout 输出库存和拒绝的订单数

int main() {
    int stock = 5;
    int rejected = 0;
    for (int change : {-2, 4, -8, -1}) {
        int next = stock + change;
        if (next < 0) {
            rejected++;
            continue;  // 整单拒绝，库存保持原值。
        }
        stock = next;
    }
    std::cout << stock << " " << rejected << "\n";
}
