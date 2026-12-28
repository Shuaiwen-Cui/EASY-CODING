#include <functional>
#include <initializer_list>
#include <iostream>
#include <queue>
#include <vector>

int main() {
    // greater 让数值最小的元素处在堆顶。
    std::priority_queue<int, std::vector<int>, std::greater<int>> heap;
    for (int value : {5, 2, 7, 1}) {
        heap.push(value);
    }

    if (heap.size() >= 2) {
        int first = heap.top();
        heap.pop();
        int second = heap.top();
        heap.pop();
        std::cout << first << " " << second << "\n";
    }
}
