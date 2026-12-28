---
chapter: 36
diagram: strip
output: |-
  red 3
  blue 2
steps:
  - ['*Red blue red BLUE red', '*当前词=red|red=1|blue=0', '逗号结束第一个词。把 Red 转成小写，第一次遇到 red，记下它的位置。']
  - ['~Red *blue red BLUE red', '*当前词=blue|red=1|blue=1', '新词 blue 排在 red 后面，两者目前各出现一次。']
  - ['~Red ~blue *red BLUE red', '当前词=red|*red=2|blue=1', '感叹号只负责分词，不属于单词。red 的计数加一。']
  - ['~Red ~blue ~red *BLUE red', '当前词=blue|red=2|*blue=2', '全大写的 BLUE 也归入已有的 blue。']
  - ['~Red ~blue ~red ~BLUE *red', '*red=3|blue=2|输出顺序=red → blue', '扫描结束，按首次出现的顺序输出，先 red 再 blue。']
---

# 词频统计

统计 `Red, blue red! BLUE red.` 的词频，忽略大小写，按单词首次出现的顺序输出。

<!-- demo -->

## 分词与计数

连续的 ASCII 英文字母组成一个词，其他字符都作分隔符。统一转为小写，得到 `red, blue, red, blue, red`。只按空格切分会把 `red!` 和 `red.` 当成两个词。

新词建记录，旧词加次数。输出时保留首次出现的顺序。

| 语言 | 查找单词 | 保留顺序 |
| --- | --- | --- |
| C | 逐条比较 | 新词追加到末尾 |
| C++ | 哈希表 | 另存新词列表 |
| Python | 字典 | 按插入顺序遍历 |

## 易错点

删掉最后的句点，`red` 仍应计入。逐字符扫描时，遇到分隔符或到达文本末尾都要处理已读到的单词。

<!-- examples -->

## 练习

换成 `Go,GO...stop go`，再试 `!!!`。会出现空单词吗？

??? tip "写完再核对"
    第一组依次输出 `go 3` 和 `stop 1`。连续标点不产生空单词，第二组没有输出。
