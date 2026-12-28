---
chapter: 16
output: '20 11'
diagram: pointer-array
steps:
  - ["int values[] =",{},"原数组有四个整数，下标从 0 开始。"]
  - ["size_t length =",{"size":4},"数组字节数 ÷ 单项字节数 = 4。"]
  - ["int all =",{"start":0,"length":4},"从 values[0] 开始，读 4 项。"]
  - ["int total =",{"start":0,"length":4,"total":0},"total 清零。下排是函数内的下标。"]
  - ["total += data[i]",{"start":0,"length":4,"i":0,"total":2},"data[0] 读到 2。0 + 2 = 2。"]
  - ["total += data[i]",{"start":0,"length":4,"i":1,"total":7},"data[1] 读到 5。2 + 5 = 7。"]
  - ["total += data[i]",{"start":0,"length":4,"i":2,"total":13},"data[2] 读到 6。7 + 6 = 13。"]
  - ["total += data[i]",{"start":0,"length":4,"i":3,"total":20},"data[3] 读到 7。13 + 7 = 20。"]
  - ["return total;",{"start":0,"length":4,"total":20,"done":true},"返回 20。原数组不变。"]
  - ["int part =",{"start":1,"length":2},"从 values[1] 开始，只读 2 项。"]
  - ["int total =",{"start":1,"length":2,"total":0},"重新调用 sum，total 和下标都从 0 开始。"]
  - ["total += data[i]",{"start":1,"length":2,"i":0,"total":5},"data[0] 对应 values[1]。0 + 5 = 5。"]
  - ["total += data[i]",{"start":1,"length":2,"i":1,"total":11},"data[1] 对应 values[2]。5 + 6 = 11。"]
  - ["return total;",{"start":1,"length":2,"total":11,"done":true},"返回 11。最后的 7 不在范围内。"]
  - ["printf(\"%d %d",{"out":"20 11"},"回到 main，打印 all 和 part。"]
---

# 数组传参

把数组交给函数，要告诉它**从哪里开始，读几项**。对 `{2, 5, 6, 7}`，`sum(values, 4)` 求全部四项的和，`sum(values + 1, 2)` 只加中间的 5 和 6。

## 计算长度

在定义数组的 `main` 中，`sizeof values` 是整个数组的字节数，`sizeof values[0]` 是一项的字节数。两者相除得到元素个数。若一个整数占 4 字节，结果就是 16 除以 4，等于 4。

`sizeof` 返回无符号整数类型 `size_t` 的值。示例用它保存长度和下标。

<!-- demo -->

## 数组退化

调用 `sum(values, length)` 时，`values` 转换为指向首元素的指针 `&values[0]`。这种转换常叫**数组退化**。函数收到的是地址，原数组仍在 `main` 中。

参数 `const int *data` 允许读取整数，禁止通过 `data` 改写它。参数写成 `const int data[]` 也按指针处理。此时 `sizeof data` 只给出指针大小，无法算出数组长度。

## 对照下标

`values + 1` 向后移动一个整数的位置，得到 `&values[1]`。`data[i]` 等价于 `*(data + i)`，从本次起点向后数 `i` 项再取值。

| 调用 | `data[0]` | `data[1]` | 相加的数 |
| --- | --- | --- | --- |
| `sum(values, 4)` | `values[0]` | `values[1]` | 2、5、6、7 |
| `sum(values + 1, 2)` | `values[1]` | `values[2]` | 5、6 |
| `sum(values + 2, 2)` | `values[2]` | `values[3]` | 6、7 |

<!-- examples -->

## 易错点

从下标 1 开始只剩三项。若传长度 4，最后会访问越界的 `values[4]`。先确认起点在 0 到总长度之间，再用总长度减起点，算出最多能读几项。

`values + 4` 指向末项之后，可以传给 `sum` 并指定长度 0，但不能解引用。

## 选择范围

试试起点 3、长度 2。图解会拦住越界读取，实际程序要自行检查。再找出一种和为 13 的选法。

<section id="practice" class="trace practice" data-lab="slice" aria-label="试着改变数组起点和长度" data-search-exclude></section>

## 练习

从同一个起点分别求最后两项的和、零项的和。解释为什么 `sum(values + 3, 2)` 会越界。

??? tip "写完再核对"
    `sum(values + 2, 2)` 得到 13。`sum(values + 2, 0)` 不进入循环，返回 0。从下标 3 开始只剩一个 7，不能再读两项。

下一章用[指针传参](pointer-args.md)把计算结果写回调用方。
