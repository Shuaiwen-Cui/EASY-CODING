#include <cstddef>  // 用 size_t 遍历距离表的下标
#include <iostream>  // 用 cout 输出各顶点的最短距离
#include <queue>  // 用 queue 按发现顺序处理顶点
#include <vector>  // 用 vector 保存邻接表和距离表

using Graph = std::vector<std::vector<int>>;

Graph make_graph() {
    Graph graph(5);
    // 无向边的两个端点互为邻居。
    auto connect = [&](int a, int b) {
        graph[a].push_back(b);
        graph[b].push_back(a);
    };
    connect(0, 1);
    connect(0, 2);
    connect(1, 3);
    connect(2, 3);
    return graph;
}

int main() {
    Graph graph = make_graph();
    std::vector<int> distance(graph.size(), -1);
    std::queue<int> waiting;
    distance[0] = 0;
    waiting.push(0);

    while (!waiting.empty()) {
        int u = waiting.front();
        waiting.pop();
        for (int v : graph[u]) {
            if (distance[v] == -1) {
                distance[v] = distance[u] + 1;  // 入队时就标记。
                waiting.push(v);
            }
        }
    }

    for (std::size_t i = 0; i < distance.size(); i++) {
        std::cout << (i == 0 ? "" : " ") << distance[i];
    }
    std::cout << "\n";
}
