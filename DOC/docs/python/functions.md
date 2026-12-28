---
chapter: 5
output: '18 21'
---

# 函数传参

第一行就定义了 `adjust`，为什么图解从下面的 `raw = 18` 开始？

<!-- demo -->

## 定义与调用

`def` 定义函数。冒号后缩进的两行是函数体，调用时才执行。

执行 `corrected = adjust(raw, 3)` 时，`reading` 按位置接收 18，`offset` 接收 3。加法让局部名字 `reading` 指向 21，外面的 `raw` 仍指向 18。

`return reading` 把 21 交回调用处，赋给 `corrected`。最后的 `print` 与 `raw = 18` 对齐，在函数外运行。

<!-- examples -->

## 易错点

在文件末尾写 `print(reading)` 会报 `NameError`，参数名只在函数内部有效。调试语句应放在 `return` 之前，保持四个空格的缩进。

## 练习

把调用改为 `adjust(reading=raw, offset=-2)`，再交换两个带名字的参数，比较两次输出。

??? tip "写完再核对"
    交换后写成 `adjust(offset=-2, reading=raw)`。两次都输出 `18 16`。写明参数名后，Python 根据名字给参数配对。可以在函数体的第一行加上 `print(reading, offset)`，确认两次收到的依次都是 18 和 −2。
