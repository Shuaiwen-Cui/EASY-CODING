#include <deque>  // 用 deque 在队首和队尾添加任务
#include <iostream>  // 用 cout 输出首个任务和耗时
#include <string>  // 用 string 保存打印任务的名称
#include <tuple>  // 用 make_tuple 汇总任务和耗时
#include <utility>  // 用 pair 配对任务名与耗时

int main() {
    std::deque<std::pair<std::string, int>> jobs;
    jobs.push_back({"A", 2});
    jobs.push_front({"B", 5});

    auto [name, minutes] = jobs.front();
    jobs.pop_front();
    int total = minutes + jobs.front().second;
    auto report = std::make_tuple(name, minutes, total);

    auto [first, duration, sum] = report;
    std::cout << first << " " << duration << " " << sum << "\n";
}
