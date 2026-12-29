#include <stdio.h>  // printf 输出每个顶点的邻居数

enum { N = 5 };

struct Neighbors {
    int to[N];
    int count;
};

int main(void) {
    struct Neighbors graph[N] = {0};
    int edges[][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}};
    for (size_t i = 0; i < sizeof edges / sizeof edges[0]; i++) {
        int a = edges[i][0], b = edges[i][1];
        // 无向边需要在两个端点各记一次。
        graph[a].to[graph[a].count++] = b;
        graph[b].to[graph[b].count++] = a;
    }

    for (int v = 0; v < N; v++) {
        printf("%d%c", graph[v].count, v + 1 == N ? '\n' : ' ');
    }
    return 0;
}
