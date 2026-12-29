#include <cstddef>  // 用 size_t 记录最重包裹的下标
#include <iostream>  // 用 cout 输出最重包裹的信息
#include <string>  // 用 string 保存运单号和目的地
#include <vector>  // 用 vector 保存多条包裹记录

struct Parcel {
    std::string id;
    std::string destination;
    int weight;
};

int main() {
    const std::vector<Parcel> parcels = {
        {"A07", "South", 3},
        {"B02", "North", 5},
        {"C15", "East", 4}
    };
    if (parcels.empty()) {
        std::cout << "no data\n";
        return 0;
    }

    std::size_t best = 0;  // 用下标记住整条记录，避免字段错配。
    for (std::size_t i = 1; i < parcels.size(); i++) {
        if (parcels[i].weight > parcels[best].weight) {
            best = i;
        }
    }
    const Parcel& chosen = parcels[best];
    std::cout << chosen.id << " " << chosen.destination << " "
              << chosen.weight << "\n";
}
