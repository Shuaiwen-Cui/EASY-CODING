#include <iostream>
#include <map>
#include <sstream>
#include <string>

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
