---
chapter: 1
output: '18 21'
---

# 变量与赋值

`print(previous, temp)` 里的逗号为什么显示成了空格？

[课程大纲](../outline.md)　·　[运行指南](../run.md)　·　[语法速查](../reference.md)

<!-- demo -->

## 赋值与输出

`temp = 18` 让名字 `temp` 指向整数 18。用 `print(type(temp))` 可以看到它的类型是 `int`。

执行 `previous = temp` 后，两个名字都指向 18。`temp = temp + 3` 让 `temp` 指向 21，`previous` 仍指向 18。

逗号用来分隔传给 `print` 的两个参数。打印时，`print` 默认在两个值之间放空格，最后换行。交换两个名字的位置会输出 `21 18`，变量值保持不变。

<!-- examples -->

## 易错点

`temp = "18"` 保存的是文字。再加整数 3 会报 `TypeError`。去掉引号，或用 `int("18")` 转成整数。

## 练习

只改最后一行，用 `sep` 指定分隔符，让输出变成 `18 -> 21`。再把初始温度改为 0。

??? tip "写完再核对"
    写成 `print(previous, temp, sep=" -> ")`。引号里面的两个空格也会打印出来。起始温度为 0 时，输出为 `0 -> 3`。
