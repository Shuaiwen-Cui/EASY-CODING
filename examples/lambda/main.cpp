#include <algorithm>  // 用 sort 按自定义规则排列读数
#include <cmath>  // 用 abs 计算温度差的绝对值
#include <iostream>  // 用 cout 输出排序后的读数
#include <vector>  // 用 vector 保存待排序的温度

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
