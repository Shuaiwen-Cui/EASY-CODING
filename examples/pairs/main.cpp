#include <deque>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>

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
