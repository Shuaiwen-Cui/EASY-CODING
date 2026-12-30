#include <cstddef>  // 用 size_t 表示顶点编号
#include <iostream>  // 用 cout 输出连通分量个数
#include <vector>  // 用 vector 保存邻接表和访问标记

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

void visit(const Graph& graph, std::size_t u, std::vector<bool>& seen) {
    seen[u] = true;
    for (int v : graph[u]) {
        if (!seen[v]) {
            visit(graph, v, seen);
        }
    }
}

int main() {
    Graph graph = make_graph();
    std::vector<bool> seen(graph.size(), false);
    int components = 0;
    for (std::size_t i = 0; i < graph.size(); i++) {
        if (!seen[i]) {
            components++;  // 从一个新起点走完它所属的连通分量。
            visit(graph, i, seen);
        }
    }
    std::cout << components << "\n";
}
