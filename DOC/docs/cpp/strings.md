---
chapter: 9
output: 'Room B 17'
stdin: 'Room B:17'
steps:
  - ['!std::getline', '*整行=Room B:17|长度=9', '保留名称中的空格，换行符不放进字符串。']
  - ['auto pos =', '字符=:|*下标=6', '从下标零开始数，冒号是第七个字符。']
  - ['std::string room =', '起点=0|长度=6|*房间=Room B', '取出冒号前面的六个字符。']
  - ['std::string code =', '起点=7|*编号=17', '越过分隔符后一直取到行尾。']
---

# 字符串

怎样把 `Room B:17` 拆成房间名和编号，保留名称中间的空格？

<!-- demo -->

## 读取与查找

`<string>` 提供 `std::string`。`std::cin >> line` 读到空格就停，只得到 `Room`。`std::getline(std::cin, line)` 读取整行，保留中间的空格。

`line.find(':')` 返回首个冒号的下标，`auto` 让编译器推断 `pos` 的类型。找不到时结果是 `std::string::npos`，要先检查再计算下一个位置。

## 截取子串

`line.substr(0, pos)` 从开头取 6 个字符。`line.substr(pos + 1)` 省略长度，从冒号后取到末尾。两次都返回新字符串，原来的 `line` 保持不变。

<!-- examples -->

## 易错点

`substr` 的第二个参数表示长度。写成 `line.substr(pos + 1, 1)`，编号 `17` 只剩 `1`。把编号保留成字符串还能保住 `007` 开头的零。

## 练习

输入 `Lab A:007`，改成先输出编号，再用一对方括号括住房间名。再试试不含冒号的 `Lab A`。

??? tip "写完再核对"
    将最后一行输出改成 `std::cout << code << " [" << room << "]\n";`，得到 `007 [Lab A]`。第二次输入会触发已有检查，输出 `Missing separator`。
