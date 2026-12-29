#include <algorithm>  // 提供排序、计数和查找算法
#include <iostream>  // 用 cout 输出查找位置和次数
#include <vector>  // 用 vector 保存各项报价

int main() {
    std::vector<int> prices = {8, 3, 8, 12};
    auto first = std::find(prices.begin(), prices.end(), 8);
    auto original = first - prices.begin();
    auto copies = std::count(prices.begin(), prices.end(), 8);

    std::sort(prices.begin(), prices.end());
    auto it = std::lower_bound(prices.begin(), prices.end(), 6);
    std::cout << original << " " << copies << " ";
    if (it == prices.end()) {
        std::cout << "none\n";
    } else {
        std::cout << it - prices.begin() << " " << *it << "\n";
    }
}
