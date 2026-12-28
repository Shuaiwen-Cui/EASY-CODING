---
chapter: 5
output: '18 21'
---

# 函数传参

C 按值传参。调用 `adjust(raw, 3)` 时，函数拿到读数 18 的副本。副本加 3 得到 21，原来的 `raw` 仍为 18。

<!-- demo -->

## 调用与返回

`int adjust(int reading, int offset)` 中，函数名前的 `int` 是返回类型，括号里的两个 `int` 是参数类型。

程序从 `main` 开始，执行到 `int corrected = adjust(raw, 3);` 时才调用函数。

1. `reading` 接收 18，`offset` 接收 3。
2. `reading = reading + offset;` 把局部变量 `reading` 改为 21。
3. `return reading;` 把 21 交回 `main`，用它初始化 `corrected`。

<!-- examples -->

## 易错点

单写 `adjust(raw, 3);` 会丢掉返回值。要保留校正结果，记得用变量接收。

## 练习

先给原始读数加 3，再给第一次的结果减 2。打印原始读数和两次结果。

??? tip "写完再核对"
    加上 `int final_reading = adjust(corrected, -2);`，再用 `printf("%d %d %d\n", raw, corrected, final_reading);` 输出 `18 21 19`。若最后得到 16，检查第二次是否误传了 `raw`。

## 延伸阅读

直接修改原变量，见[指针](pointers.md)和[指针传参](pointer-args.md)。函数调用自己，见[递归求和](../basics/recursion.md)。
