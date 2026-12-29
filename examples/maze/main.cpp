#include <iostream>  // 用 cout 输出到达终点的最少步数
#include <queue>  // 用 queue 逐层处理待访问的格子
#include <string>  // 用 string 保存迷宫中的一行
#include <utility>  // 用 pair 组合行列坐标和移动偏移量
#include <vector>  // 用 vector 保存迷宫和距离表

int shortest_path(const std::vector<std::string>& grid) {
    using Cell = std::pair<int, int>;
    const int rows = static_cast<int>(grid.size());
    std::vector<std::vector<int>> dist;
    std::queue<Cell> waiting;

    for (int r = 0; r < rows; r++) {
        dist.emplace_back(grid[r].size(), -1);
        for (int c = 0; c < static_cast<int>(grid[r].size()); c++) {
            if (grid[r][c] == 'S') {
                dist[r][c] = 0;
                waiting.push({r, c});
            }
        }
    }

    const Cell directions[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    while (!waiting.empty()) {
        auto [r, c] = waiting.front();
        waiting.pop();
        if (grid[r][c] == 'E') {
            return dist[r][c];
        }
        for (auto [dr, dc] : directions) {
            int nr = r + dr, nc = c + dc;
            // 先确认新位置在网格内，再访问它的内容。
            if (nr < 0 || nr >= rows || nc < 0 ||
                nc >= static_cast<int>(grid[nr].size())) {
                continue;
            }
            if (grid[nr][nc] == '#' || dist[nr][nc] != -1) {
                continue;
            }
            dist[nr][nc] = dist[r][c] + 1;
            waiting.push({nr, nc});
        }
    }
    return -1;
}

int main() {
    const std::vector<std::string> grid = {"S..#", ".#..", "...E"};
    std::cout << shortest_path(grid) << "\n";
}
