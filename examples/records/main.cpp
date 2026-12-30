#include <cstddef>  // 用 size_t 记录最低库存项的下标
#include <iostream>  // 用 cout 输出货号和剩余库存
#include <string>  // 用 string 保存商品货号
#include <vector>  // 用 vector 保存商品库存记录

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
