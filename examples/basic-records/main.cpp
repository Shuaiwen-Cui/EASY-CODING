#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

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
