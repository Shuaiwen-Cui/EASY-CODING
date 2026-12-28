#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

struct Meeting {
    int start;
    int end;
};

int main() {
    std::vector<Meeting> meetings = {{0, 6}, {1, 3}, {2, 5}, {3, 4}, {4, 7}};
    std::sort(meetings.begin(), meetings.end(), [](Meeting a, Meeting b) {
        return a.end < b.end;
    });

    int free_from = std::numeric_limits<int>::lowest();
    int count = 0;
    for (const auto& meeting : meetings) {
        if (meeting.start >= free_from) {  // 允许首尾相接。
            count++;
            free_from = meeting.end;
        }
    }
    std::cout << count << "\n";
}
