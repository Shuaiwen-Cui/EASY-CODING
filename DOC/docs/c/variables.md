---
chapter: 1
output: '18 21'
---

# 变量与赋值

早上 18℃，中午升了 3℃。要同时打印两次读数，就在更新 `temp` 前，用 `previous` 保存原值。

[课程大纲](../outline.md)　·　[运行指南](../run.md)　·　[语法速查](../reference.md)

<!-- demo -->

## 定义与更新

程序从 `main` 开始执行。`int main(void)` 表示它不接收参数，返回一个整数。

1. `int temp = 18;` 定义整数变量并给它初值 18，这叫**初始化**。
2. `int previous = temp;` 把当前的 18 复制给新变量 `previous`。
3. `temp = temp + 3;` 先算右边的 18 加 3，再写回 `temp`。`previous` 仍为 18。

## 打印整数

`#include <stdio.h>` 提供 `printf` 的声明。`printf("%d %d\n", previous, temp);` 依次用两个整数替换 `%d`，中间保留空格，`\n` 表示换行。`return 0;` 表示程序正常结束。

<!-- examples -->

## 易错点

在同一代码块里再次写 `int temp = ...;` 会重复定义。更新时直接写 `temp = ...;`。

## 练习

定义整数变量 `change` 保存温差，依次打印早上和中午的温度，再打印温差。

??? tip "写完再核对"
    更新 `temp` 后写 `int change = temp - previous;`，再用 `printf("%d %d %d\n", previous, temp, change);` 输出 `18 21 3`。把升温改成降温，第三个数应为负。
