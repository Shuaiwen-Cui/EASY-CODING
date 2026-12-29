#include <initializer_list>  // 用初始化列表依次提供四个标签
#include <iostream>  // 用 cout 输出标签及其统计结果
#include <map>  // 用 map 按标签排序并统计次数
#include <set>  // 用 set 判断标签是否首次出现
#include <string>  // 用 string 保存标签文字
#include <unordered_map>  // 用 unordered_map 记录首次下标

int main() {
    std::map<std::string, int> counts;
    std::set<std::string> seen;
    std::unordered_map<std::string, int> first;
    int position = 0;
    for (std::string code : {"B", "A", "C", "A"}) {
        counts[code]++;
        if (seen.insert(code).second) {
            first[code] = position;
        }
        position++;
    }
    auto entry = counts.begin();
    std::cout << entry->first << " " << entry->second << " "
              << seen.size() << " " << first.at("A") << "\n";
}
