#include <stdio.h>  // printf 输出最短步数，puts 输出无解标记

enum { ROWS = 3, COLS = 4 };

struct Cell {
    int row, col;
};

int main(void) {
    const char maze[ROWS][COLS + 1] = {"S..#", ".#..", "...E"};
    int distance[ROWS][COLS];
    struct Cell queue[ROWS * COLS];
    int head = 0, tail = 0;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            distance[r][c] = -1;
            if (maze[r][c] == 'S') {
                struct Cell start = {r, c};
                queue[tail++] = start;
                distance[r][c] = 0;
            }
        }
    }

    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    while (head < tail) {
        struct Cell cur = queue[head++];
        if (maze[cur.row][cur.col] == 'E') {
            printf("%d\n", distance[cur.row][cur.col]);
            return 0;
        }
        for (int d = 0; d < 4; d++) {
            int r = cur.row + directions[d][0];
            int c = cur.col + directions[d][1];
            // 先判断边界，再访问数组。
            if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
                continue;
            }
            if (maze[r][c] == '#' || distance[r][c] != -1) {
                continue;
            }
            struct Cell next = {r, c};
            distance[r][c] = distance[cur.row][cur.col] + 1;
            queue[tail++] = next;
        }
    }
    puts("-1");
    return 0;
}
