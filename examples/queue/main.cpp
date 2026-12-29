#include <iostream>  // 用 cout 输出任务的处理顺序
#include <queue>  // 用 queue 按先后顺序处理任务

int main() {
    std::queue<char> tasks;
    tasks.push('A');
    tasks.push('B');
    tasks.push('C');

    while (!tasks.empty()) {
        char current = tasks.front();
        tasks.pop();
        if (current == 'A') {
            tasks.push('D');  // 新任务排到 B 和 C 之后。
        }
        std::cout << current << (tasks.empty() ? "\n" : " ");
    }
}
