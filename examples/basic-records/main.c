#include <stdio.h>  // printf 输出最重包裹的信息

struct Parcel {
    const char *id;
    const char *destination;
    int weight;
};

void print_heaviest(const struct Parcel items[], size_t count) {
    if (count == 0) {
        puts("no data");
        return;
    }
    size_t best = 0;
    for (size_t i = 1; i < count; i++) {
        // 只比较重量，用下标记住整条记录。
        if (items[i].weight > items[best].weight) {
            best = i;
        }
    }
    printf("%s %s %d\n", items[best].id, items[best].destination,
           items[best].weight);
}

int main(void) {
    struct Parcel parcels[] = {
        {"A07", "South", 3},
        {"B02", "North", 5},
        {"C15", "East", 4}
    };
    print_heaviest(parcels, sizeof parcels / sizeof parcels[0]);
    return 0;
}
