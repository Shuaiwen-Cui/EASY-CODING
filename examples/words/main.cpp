#include <cctype>  // 用 tolower 将英文字母转成小写
#include <iostream>  // 用 cout 输出单词及出现次数
#include <string>  // 用 string 保存原文和当前单词
#include <unordered_map>  // 用 unordered_map 统计单词次数
#include <vector>  // 用 vector 记录单词首次出现的顺序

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
