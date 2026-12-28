#include <algorithm>
#include <iostream>
#include <vector>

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
