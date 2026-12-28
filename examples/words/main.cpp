#include <cctype>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    const std::string text = "Red, blue red! BLUE red.";
    std::unordered_map<std::string, int> counts;
    std::vector<std::string> order;
    std::string word;
    auto finish_word = [&]() {
        if (word.empty()) {
            return;
        }
        if (counts[word] == 0) {
            order.push_back(word);  // 只记录首次出现的位置。
        }
        counts[word]++;
        word.clear();
    };

    for (char c : text) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            word += static_cast<char>(std::tolower(c));
        } else {
            finish_word();
        }
    }
    finish_word();  // 最后一个词后面可能没有标点。
    for (const auto& key : order) {
        std::cout << key << " " << counts.at(key) << "\n";
    }
}
