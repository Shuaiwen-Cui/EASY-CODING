#include <iostream>  // 用 cout 输出错误次数和无效行数
#include <map>  // 用 map 按服务名统计错误次数
#include <sstream>  // 用 istringstream 逐行解析日志
#include <string>  // 用 string 保存日志行和各个字段

int main() {
    std::istringstream logs(
        "api ERROR\nweb INFO\napi ERROR\n"
        "broken\nweb ERROR\napi WARN extra\n"
    );
    std::map<std::string, int> errors;
    int invalid = 0;
    std::string line;
    while (std::getline(logs, line)) {
        std::istringstream row(line);
        std::string service, level, extra;
        if (!(row >> service >> level) || (row >> extra)) {
            invalid++;
            continue;
        }
        if (level == "ERROR") {
            errors[service]++;
        }
    }
    for (const auto& [name, count] : errors) {
        std::cout << name << " " << count << "\n";
    }
    std::cout << "invalid " << invalid << "\n";
}
