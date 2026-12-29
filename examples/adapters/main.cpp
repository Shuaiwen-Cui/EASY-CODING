#include <initializer_list>  // 用初始化列表依次提供三个编号
#include <iostream>  // 用 cout 输出三种容器的下一项
#include <queue>  // 提供普通队列和优先队列
#include <stack>  // 用 stack 保存最近加入的编号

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
