#include <initializer_list>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>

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
