# 语法速查

这里只列语法片段。完整程序见[课程大纲](outline.md)或[示例包](examples.zip)。

## 常用写法

| 要做什么 | C / C++ | Python |
| --- | --- | --- |
| [定义整数](basics/variables.md) | `int temp = 18;` | `temp = 18` |
| [加 3 后写回](basics/variables.md) | `temp = temp + 3;` | `temp = temp + 3` |
| [至少 30](basics/conditions.md) | `if (temp >= 30) { … }` | `if temp >= 30:` 后换行缩进 |
| [从 1 到 4](basics/loops.md) | `for (int i = 1; i <= 4; i++)` | `for i in range(1, 5):` |
| [条件循环](basics/while.md) | `while (i < n) { … }` | `while i < n:` 后换行缩进 |
| [退出或跳过](basics/while.md) | `break;` 或 `continue;` | `break` 或 `continue` |
| [取第 2 项](basics/arrays.md) | `t[1]` | `t[1]` |
| [取第 2 行第 3 列](basics/matrix.md) | `grid[1][2]` | `grid[1][2]` |
| [调用校正函数](basics/functions.md) | `int corrected = adjust(raw, 3);` | `corrected = adjust(raw, 3)` |
| [返回结果](basics/functions.md) | `return reading;` | `return reading` |

## 输入输出

| 机考练习 | 输入输出 | 字符串 |
| --- | --- | --- |
| C | [指定组数](c/exam-groups.md) · [读到 EOF](c/exam-eof.md) · [结束标记](c/exam-stop.md) | [整行读取](c/exam-lines.md) · [空白分词](c/exam-words.md) · [逗号分隔](c/exam-fields.md) |
| C++ | [指定组数](cpp/exam-groups.md) · [读到 EOF](cpp/exam-eof.md) · [结束标记](cpp/exam-stop.md) | [整行读取](cpp/exam-lines.md) · [空白分词](cpp/exam-words.md) · [逗号分隔](cpp/exam-fields.md) |
| Python | [指定组数](python/exam-groups.md) · [读到 EOF](python/exam-eof.md) · [结束标记](python/exam-stop.md) | [整行读取](python/exam-lines.md) · [空白分词](python/exam-words.md) · [逗号分隔](python/exam-fields.md) |

读入 `18 21`，原样打印。C 和 C++ 的语句放在 `main` 内。

=== "Python"

    [读取一行](python/input.md)，按空白拆分，再把两段文字转换成整数。`print` 默认在参数之间放一个空格。

    ```python
    previous, temp = map(int, input().split())
    print(previous, temp)
    ```

=== "C"

    引入 `#include <stdio.h>`。[读取整数](c/input.md)时用 `&` 传入地址，检查是否读到两项。打印时两个 `%d` 分别对应后面的两个整数，`\n` 表示换行。

    ```c
    int previous, temp;
    if (scanf("%d %d", &previous, &temp) == 2) {
        printf("%d %d\n", previous, temp);
    }
    ```

=== "C++"

    引入 `#include <iostream>`。[输入流](cpp/input.md)用 `>>` 读取，输出流用 `<<` 写出。在两个数之间主动输出一个空格。

    ```cpp
    int previous, temp;
    if (std::cin >> previous >> temp) {
        std::cout << previous << " " << temp << "\n";
    }
    ```

## 运算符

| 符号 | 含义 | 例子 |
| --- | --- | --- |
| `=` | 赋值 | `best = i` 记住新的下标 |
| `==` | 判断是否相等 | `i == 0` 检查是否在第一项 |
| `>` | 严格大于 | `t[i] > t[best]` 遇到并列时保留先前记录 |
| `>=` | 大于或等于 | `t[i] >= t[best]` 遇到并列时更新记录 |
| `%` | 取余 | `7 % 4` 得到 `3` |
| `/` 和 `//` | [除法](basics/numbers.md) | C 和 C++ 的 `7 / 4` 得到 `1`。Python 的 `7 / 4` 得到 `1.75`，`7 // 4` 得到 `1` |
| `&&` 和 `and` | 两个条件都成立 | C 和 C++ 写 `i >= 0 && i < n`，Python 写 `i >= 0 and i < n` 或 `0 <= i < n` |
| `!` 和 `not` | 条件取反 | C 和 C++ 写 `!done`，Python 写 `not done` |

## 语言对照

| 任务 | C | C++ | Python |
| --- | --- | --- | --- |
| 处理文本 | [字符数组](c/strings.md) | [string](cpp/strings.md) | [strip 和 split](python/strings.md) |
| 组织记录 | [结构体](c/records.md) | [结构体](cpp/records.md) | [具名元组](python/records.md) |
| 读写文件 | [文件定位](c/files.md) | [文件流](cpp/files.md) | [Path 与编码](python/files.md) |
| 修改与复制 | [指针传参](c/pointer-args.md) | [引用和 const](cpp/references.md) | [浅复制与深复制](python/objects.md) |
| 调整范围 | [realloc 扩容](c/resize.md) | [vector 与迭代器](cpp/iterators.md) | [切片和解包](python/slices.md) |
| 排查下标越界 | [数组边界](c/debug.md) | [at 检查](cpp/debug.md) | [空列表检查](python/debug.md) |
| 综合练习 | [传感器报告](c/sensor-project.md) | [日志统计](cpp/log-project.md) | [CSV 汇总](python/csv-project.md) |

## 结构与算法

| 手头的问题 | 可回顾的章节 |
| --- | --- |
| 数据变多，操作次数怎样增长 | [复杂度](basics/complexity.md) |
| 已知前一个结点，想插入新结点 | [链表](basics/linked.md) |
| 最后放入的先取，或最早放入的先取 | [栈](basics/stack.md) · [队列](basics/queue.md) |
| 检查重复、按名字查值 | [哈希表](basics/hash.md) · [C++ 关联容器](cpp/maps.md) · [Python 字典与集合](python/dictionaries.md) |
| 表示层级，或反复取最小值 | [二叉树](basics/tree.md) · [小顶堆](basics/heap.md) |
| 表示相邻关系、求无权最短路、统计连通分量 | [图](basics/graph.md) · [广度优先](basics/bfs.md) · [深度优先](basics/dfs.md) |
| 按规则逐步更新数量 | [模拟与计数](basics/simulate.md) |
| 排好顺序、定位边界、找一对数 | [插入排序](basics/sort.md) · [二分查找](basics/binary.md) · [双指针](basics/pointers-two.md) |
| 连续几项求和、反复查区间和、批量更新区间 | [滑动窗口](basics/window.md) · [前缀和](basics/prefix.md) · [差分](basics/difference.md) |
| 把问题拆小，或列举所有组合 | [递归](basics/recursion.md) · [回溯](basics/backtrack.md) |
| 安排互不冲突的会议，或统计爬楼梯的走法 | [贪心](basics/greedy.md) · [动态规划](basics/dp.md) |

**练习**　[成绩统计](basics/scores.md)、[词频统计](basics/words.md)、[通讯录](basics/contacts.md)、[计算器](basics/calculator.md)、[迷宫寻路](basics/maze.md)

遇到输出不符合预期，先打印变化前后的值，再测[边界](basics/debug.md)。
