# 课程大纲 { #outline }

[运行指南](run.md)　·　[语法速查](reference.md)　·　[下载全部示例](examples.zip){ download="EASY-CODING-examples.zip" }

## 基础语法

左列看图解，右侧选语言。前 5 章用同一道题，第 6～13 章换题练习。

| 编程基础 | C | C++ | Python |
| --- | --- | --- | --- |
| [01 变量与赋值](basics/variables.md) | [C](c/variables.md) | [C++](cpp/variables.md) | [Python](python/variables.md) |
| [02 条件判断](basics/conditions.md) | [C](c/conditions.md) | [C++](cpp/conditions.md) | [Python](python/conditions.md) |
| [03 for 循环](basics/loops.md) | [C](c/loops.md) | [C++](cpp/loops.md) | [Python](python/loops.md) |
| [04 数组遍历](basics/arrays.md) | [C](c/arrays.md) | [C++](cpp/arrays.md) | [Python](python/arrays.md) |
| [05 函数传参](basics/functions.md) | [C](c/functions.md) | [C++](cpp/functions.md) | [Python](python/functions.md) |
| [06 数值运算](basics/numbers.md) | [C](c/numbers.md) | [C++](cpp/numbers.md) | [Python](python/numbers.md) |
| [07 输入输出](basics/input.md) | [C](c/input.md) | [C++](cpp/input.md) | [Python](python/input.md) |
| [08 while 循环](basics/while.md) | [C](c/while.md) | [C++](cpp/while.md) | [Python](python/while.md) |
| [09 字符串](basics/strings.md) | [C](c/strings.md) | [C++](cpp/strings.md) | [Python](python/strings.md) |
| [10 二维数组](basics/matrix.md) | [C](c/matrix.md) | [C++](cpp/matrix.md) | [Python](python/matrix.md) |
| [11 记录与字段](basics/records.md) | [C](c/records.md) | [C++](cpp/records.md) | [Python](python/records.md) |
| [12 文件读写](basics/files.md) | [C](c/files.md) | [C++](cpp/files.md) | [Python](python/files.md) |
| [13 调试与测试](basics/debug.md) | [C](c/debug.md) | [C++](cpp/debug.md) | [Python](python/debug.md) |

## 数据结构

- [14 复杂度](basics/complexity.md)
- [15 链表](basics/linked.md)
- [16 栈](basics/stack.md)
- [17 队列](basics/queue.md)
- [18 哈希表](basics/hash.md)
- [19 递归](basics/recursion.md)
- [20 二叉树](basics/tree.md)
- [21 优先队列](basics/heap.md)
- [22 图与邻接表](basics/graph.md)

## 常用算法

- [23 模拟](basics/simulate.md)
- [24 插入排序](basics/sort.md)
- [25 二分查找](basics/binary.md)
- [26 双指针](basics/pointers-two.md)
- [27 滑动窗口](basics/window.md)
- [28 前缀和](basics/prefix.md)
- [29 差分](basics/difference.md)
- [30 回溯](basics/backtrack.md)
- [31 广度优先搜索](basics/bfs.md)
- [32 深度优先搜索](basics/dfs.md)
- [33 贪心](basics/greedy.md)
- [34 动态规划](basics/dp.md)

## 综合练习

- [35 成绩统计](basics/scores.md)
- [36 词频统计](basics/words.md)
- [37 通讯录](basics/contacts.md)
- [38 计算器](basics/calculator.md)
- [39 迷宫寻路](basics/maze.md)

## C { #c }

- [14 位运算](c/bits.md)
- [15 指针](c/pointers.md)
- [16 数组传参](c/pointer-array.md)
- [17 指针传参](c/pointer-args.md)
- [18 动态内存](c/memory.md)
- [19 内存扩容](c/resize.md)
- [20 多文件编程](c/modules.md)
- [21 滑动均值](c/filter.md)
- [22 传感器报告](c/sensor-project.md)

### C 机考专项 { #c-exam }

| 章节 | 练习内容 |
| --- | --- |
| [23 单组输入与输出](c/exam-pair.md) | 一行两个数 |
| [24 指定组数 T](c/exam-groups.md) | 第一行给出测试组数 |
| [25 读到文件结束 EOF](c/exam-eof.md) | 组数未知，读到输入结束 |
| [26 遇到结束标记](c/exam-stop.md) | 读到 `0 0` 停止 |
| [27 跨行读数组与空格输出](c/exam-array.md) | 读满 `n` 个数，控制行首行尾空格 |
| [28 整行读取与字符统计](c/exam-lines.md) | 读完数字再读含空格的文本，保留空行 |
| [29 按空白分词与拼接](c/exam-words.md) | 合并连续空格，倒序输出单词 |
| [30 逗号分隔与空字段](c/exam-fields.md) | 保留前导零、连续逗号和行末空字段 |
| [31 查找重叠子串](c/exam-find.md) | 从上一次命中的下一位继续找 |
| [32 筛选成绩记录](c/exam-scores.md) | 混合读入编号、姓名和分数，按条件输出 |

## C++ { #cpp }

- [14 引用与遍历](cpp/references.md)
- [15 迭代器失效](cpp/iterators.md)
- [16 双端队列](cpp/pairs.md)
- [17 栈与队列](cpp/adapters.md)
- [18 关联容器](cpp/maps.md)
- [19 排序与查找](cpp/algorithms.md)
- [20 Lambda](cpp/lambda.md)
- [21 构造与析构](cpp/classes.md)
- [22 继承与多态](cpp/inheritance.md)
- [23 日志统计](cpp/log-project.md)

### C++ 机考专项 { #cpp-exam }

| 章节 | 练习内容 |
| --- | --- |
| [24 单组输入与输出](cpp/exam-pair.md) | 一行两个数 |
| [25 指定组数 T](cpp/exam-groups.md) | 第一行给出测试组数 |
| [26 读到文件结束 EOF](cpp/exam-eof.md) | 组数未知，读到输入结束 |
| [27 遇到结束标记](cpp/exam-stop.md) | 读到 `0 0` 停止 |
| [28 跨行读数组与空格输出](cpp/exam-array.md) | 读满 `n` 个数，控制行首行尾空格 |
| [29 整行读取与字符统计](cpp/exam-lines.md) | 读完数字再读含空格的文本，保留空行 |
| [30 按空白分词与拼接](cpp/exam-words.md) | 合并连续空格，倒序输出单词 |
| [31 逗号分隔与空字段](cpp/exam-fields.md) | 保留前导零、连续逗号和行末空字段 |
| [32 查找重叠子串](cpp/exam-find.md) | 从上一次命中的下一位继续找 |
| [33 筛选成绩记录](cpp/exam-scores.md) | 混合读入编号、姓名和分数，按条件输出 |

## Python

- [14 列表复制](python/objects.md)
- [15 切片与解包](python/slices.md)
- [16 推导式与生成器](python/comprehensions.md)
- [17 内置函数](python/builtins.md)
- [18 字典与集合](python/dictionaries.md)
- [19 计数与分组](python/collections.md)
- [20 组合筛选](python/tools.md)
- [21 模块与异常](python/modules.md)
- [22 类与实例](python/classes.md)
- [23 CSV 汇总](python/csv-project.md)

### Python 机考专项 { #python-exam }

| 章节 | 练习内容 |
| --- | --- |
| [24 单组输入与输出](python/exam-pair.md) | 一行两个数 |
| [25 指定组数 T](python/exam-groups.md) | 第一行给出测试组数 |
| [26 读到文件结束 EOF](python/exam-eof.md) | 组数未知，读到输入结束 |
| [27 遇到结束标记](python/exam-stop.md) | 读到 `0 0` 停止 |
| [28 跨行读数组与空格输出](python/exam-array.md) | 读满 `n` 个数，控制行首行尾空格 |
| [29 整行读取与字符统计](python/exam-lines.md) | 读完数字再读含空格的文本，保留空行 |
| [30 按空白分词与拼接](python/exam-words.md) | 合并连续空格，倒序输出单词 |
| [31 逗号分隔与空字段](python/exam-fields.md) | 保留前导零、连续逗号和行末空字段 |
| [32 查找重叠子串](python/exam-find.md) | 从上一次命中的下一位继续找 |
| [33 筛选成绩记录](python/exam-scores.md) | 混合读入编号、姓名和分数，按条件输出 |
