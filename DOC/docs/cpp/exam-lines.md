---
chapter: 29
exam: 6
---

# 整行读取与字符统计

## 题目

**输入**　第一行是 `T`（1～100），接下来恰有 `T` 行文本。每行最多 200 个可打印 ASCII 字符，可能为空，也可能以空格开头或结尾。

**输出**　每行依次打印英文字母数、数字字符数、普通空格数，以一个空格分隔。标点和换行忽略。样例中 `Room` 后有两个空格，下一行留空。

<!-- sample -->

## 读完数字再读整行

<!-- demo -->

`std::cin >> t` 会留下行尾换行符。引入 `<limits>`，在循环前执行一次 `std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');`，跳过首行余下内容。之后每轮用 `std::getline(std::cin, line)` 取一整行。

这里用 `std::ws` 会连后续的空行和行首空格一起跳过。遍历时用 `unsigned char`，分别用 `std::isalpha(ch)`、`std::isdigit(ch)` 和 `ch == ' '` 判断三类字符。

<!-- examples -->

## 再练一次

只保留每行中的数字字符，原顺序输出，保留前导零。没有数字时打印 `NONE`。样例的三行结果依次是 `07`、`NONE`、`9`。
