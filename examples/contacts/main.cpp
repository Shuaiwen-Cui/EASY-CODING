#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, std::string> contacts;
    contacts["Ann"] = "018";  // 电话按字符串保存，保留前导零。
    contacts["Bo"] = "027";
    contacts["Ann"] = "019";

    auto lookup = [&](const std::string& name) {
        auto it = contacts.find(name);
        if (it == contacts.end()) {
            std::cout << "missing\n";
        } else {
            std::cout << it->second << "\n";
        }
    };

    lookup("Ann");
    contacts.erase("Bo");
    lookup("Bo");
}
