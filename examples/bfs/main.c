#include <stdio.h>  // printf 输出起点到各顶点的最短距离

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

int main(void) {
    int distance[N];
    for (int v = 0; v < N; v++) {
        distance[v] = -1;
    }
    int queue[N];
    int head = 0, tail = 0;
    queue[tail++] = 0;
    distance[0] = 0;

    while (head < tail) {
        int v = queue[head++];
        for (int i = 0; i < graph[v].count; i++) {
            int u = graph[v].to[i];
            if (distance[u] == -1) {
                // 入队时标记，保证每个顶点最多排一次队。
                distance[u] = distance[v] + 1;
                queue[tail++] = u;
            }
        }
    }
    for (int v = 0; v < N; v++) {
        printf("%d%c", distance[v], v + 1 == N ? '\n' : ' ');
    }
    return 0;
}
