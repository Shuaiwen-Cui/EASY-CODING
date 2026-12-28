---
chapter: 23
output: |-
  api 2
  web 1
  invalid 2
steps:
  - ['std::istringstream row(line)', '*服务行=api ERROR|无效行=0', '给第一行创建独立的输入流。']
  - ['errors[service]++;', '*api=1|web=0|无效行=0', '读齐两个字段且级别为 ERROR，第一次计数。']
  - ['errors[service]++;', '*api=2|web=0|无效行=0', '第二行 INFO 不计入，第三行再次给 api 加一。']
  - ['invalid++;', 'api=2|web=0|*无效行=1', '第四行只有 broken 一个字段，无法凑齐两项。']
  - ['errors[service]++;', 'api=2|*web=1|无效行=1', '第五行出现 web 的第一条错误。']
  - ['invalid++;', 'api=2|web=1|*无效行=2', '最后一行多出第三项 extra，标记为无效。']
---

# 日志统计

按服务名升序列出各服务的 `ERROR` 次数，最后报告格式错误的行数。每行必须恰好有服务名和级别两项。

<!-- demo -->

## 分行校验

`std::istringstream` 把字符串当输入流。外层 `logs` 模拟文件，`std::getline` 每次取一行，内层 `row(line)` 解析字段。

若 `!(row >> service >> level)` 成立，说明字段不够。若还能读到 `extra`，说明字段过多。两种情况都给 `invalid` 加一并跳过。末尾空白不算字段。

## 按服务计数

只有级别为 `"ERROR"` 才更新 `errors[service]`。遍历 `std::map` 时用结构化绑定取得服务名和次数，默认按键升序输出。

<!-- examples -->

## 易错点

直接反复执行 `logs >> service >> level` 会跳过换行。遇到 `broken` 后，下一行的 `web` 就会被当作级别。

## 练习

在最后一行之后再加一条 `api ERROR retry`、一条 `db ERROR` 和一个空行。先判断哪些行能计入错误次数，再运行核对。

??? tip "写完再核对"
    在初始化字符串末尾再接上 `"api ERROR retry\ndb ERROR\n\n"`。第一条多了字段，空行缺少字段，只有 db 新增一次错误。依次输出 `api 2`、`db 1`、`web 1`、`invalid 4`，每项一行。

## 继续练习

在[词频统计](../basics/words.md)里，试着复用这一章的按键计数方法。题目要求按首次出现的顺序打印，先想想只用 `std::map` 能不能保留这个顺序。
