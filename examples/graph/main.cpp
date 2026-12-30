#include <cstddef>  // 用 size_t 遍历顶点编号
#include <iostream>  // 用 cout 输出每个顶点的度数
#include <vector>  // 用嵌套的 vector 保存各顶点的邻居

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
    for (std::size_t v = 0; v < graph.size(); v++) {
        std::cout << (v == 0 ? "" : " ") << graph[v].size();
    }
    std::cout << "\n";
}
