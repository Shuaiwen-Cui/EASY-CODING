#include <chrono>  // 用 steady_clock 的计数组成目录名
#include <filesystem>  // 用 filesystem 创建并清理临时目录
#include <fstream>  // 用 ofstream 写文件，ifstream 读文件
#include <iostream>  // 用 cout 输出记录条数和总销量
#include <string>  // 用 to_string 把时钟计数转成文字

int main() {
    namespace fs = std::filesystem;
    auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    auto dir = fs::temp_directory_path() / ("easy-coding-" + std::to_string(stamp));
    if (!fs::create_directory(dir)) {
        return 1;
    }
    auto path = dir / "sales.txt";
    std::ofstream out(path);
    out << "6\n10\n8\n";
    out.close();
    if (!out) {
        fs::remove(path);
        fs::remove(dir);
        return 1;
    }

    std::ifstream in(path);
    int value = 0, count = 0, total = 0;
    while (in >> value) {
        total += value;
        count++;
    }
    bool complete = in.eof() && !in.bad();
    in.close();
    fs::remove(path);
    fs::remove(dir);
    if (!complete) {
        return 1;
    }
    std::cout << count << " " << total << "\n";
}
