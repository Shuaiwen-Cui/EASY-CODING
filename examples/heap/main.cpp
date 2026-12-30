#include <functional>  // 用 greater 让最小值排到堆顶
#include <initializer_list>  // 用初始化列表提供入堆的整数
#include <iostream>  // 用 cout 输出最小的两个数
#include <queue>  // 用 priority_queue 实现小顶堆
#include <vector>  // 用 vector 存放堆中的元素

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
