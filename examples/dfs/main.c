#include <stdio.h>  // printf 输出连通分量的个数

enum { N = 5 };

struct Neighbors {
    int to[N];
    int count;
};

// 每行先写邻居列表，再写有效邻居数。顶点 4 是孤立点。
const struct Neighbors graph[N] = {
    {{1, 2}, 2},
    {{0, 3}, 2},
    {{0, 3}, 2},
    {{1, 2}, 2},
    {{0}, 0}
};

void visit(int v, int seen[]) {
    seen[v] = 1;
    for (int i = 0; i < graph[v].count; i++) {
        int u = graph[v].to[i];
        if (!seen[u]) {
            visit(u, seen);
        }
    }
}

int main(void) {
    int seen[N] = {0};
    int components = 0;
    for (int v = 0; v < N; v++) {
        // 每次从新起点出发，都会标记整个连通分量。
        if (!seen[v]) {
            components++;
            visit(v, seen);
        }
    }
    printf("%d\n", components);
    return 0;
}
