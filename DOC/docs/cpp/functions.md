---
chapter: 5
output: '18 21'
---

# 函数传参

`adjust` 把读数从 18 改成 21，为什么 `main` 里的 `raw` 仍是 18？

<!-- demo -->

## 值传递

读 `int adjust(int reading, int offset)` 时，开头的 `int` 表示返回整数，括号里的两个 `int` 分别指定两个参数的类型。

调用 `adjust(raw, 3)` 时，程序把 `raw` 的值复制给 `reading`，把 3 交给 `offset`。这种方式叫**值传递**。修改 `reading` 只会改变局部副本。

## 返回值

`return reading;` 把 21 交回 `main`，用来初始化 `corrected`。`main` 末尾的 `return 0;` 向运行环境报告程序正常结束。屏幕上的两个数来自 `std::cout`。

<!-- examples -->

## 易错点

单独写 `adjust(raw, 3);` 会丢掉返回值。想同时保留原始值和校正值，用 `int corrected = adjust(raw, 3);` 接收结果。

## 练习

先给原始值加 3，再给第一次的校正结果减 2。打印原始值和两次结果。

??? tip "写完再核对"
    在 `corrected` 定义后加上 `int finalReading = adjust(corrected, -2);`，再把 `finalReading` 加到输出中。应看到 `18 21 19`。如果末尾是 16，检查第二次调用传入的是哪个变量。
