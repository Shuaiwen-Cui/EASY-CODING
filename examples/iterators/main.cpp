#include <iostream>  // 用 cout 核对选中项、末项和长度
#include <vector>  // 用 vector 演示扩容后重新定位

int main() {
    std::vector<int> ids = {10, 20};
    auto it = ids.begin();
    ++it;
    int selected = *it;
    auto index = it - ids.begin();

    ids.reserve(ids.capacity() + 1);
    ids.push_back(30);
    auto current = ids.begin() + index;
    if (*current != selected) {
        return 1;
    }
    std::cout << *current << " " << ids.back() << " " << ids.size() << "\n";
}
