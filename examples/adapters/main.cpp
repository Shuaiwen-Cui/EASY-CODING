#include <initializer_list>
#include <iostream>
#include <queue>
#include <stack>

int main() {
    std::stack<int> history;
    std::queue<int> line;
    std::priority_queue<int> urgent;
    for (int id : {3, 8, 5}) {
        history.push(id);
        line.push(id);
        urgent.push(id);
    }
    std::cout << history.top() << " " << line.front() << " "
              << urgent.top() << "\n";
}
