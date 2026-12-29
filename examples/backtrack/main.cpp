#include <cstddef>  // 用 size_t 标记下次选择的起点
#include <iostream>  // 用 cout 逐个输出字母组合
#include <string>  // 用 string 保存字母和当前组合
#include <vector>  // 用 vector 收集选好的组合

void choose(const std::string& letters, std::size_t start,
            std::string& path, std::vector<std::string>& results) {
    if (path.size() == 2) {
        results.push_back(path);
        return;
    }
    for (std::size_t i = start; i < letters.size(); i++) {
        path.push_back(letters[i]);
        choose(letters, i + 1, path, results);
        path.pop_back();  // 撤销这一层的选择，再试下一个字母。
    }
}

int main() {
    std::string path;
    std::vector<std::string> results;
    choose("ABC", 0, path, results);
    for (std::size_t i = 0; i < results.size(); i++) {
        std::cout << (i == 0 ? "" : " ") << results[i];
    }
    std::cout << "\n";
}
