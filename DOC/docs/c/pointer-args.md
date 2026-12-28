---
chapter: 17
output: '3 2'
diagram: pointer-args
steps:
  - ["int boxes =",{"boxes":0,"loose":0},"main 用两个整数接收结果，初值都是 0。"]
  - ["pack(20, 6,",{"boxes":0,"loose":0,"live":true},"full 指向 boxes，rest 指向 loose。"]
  - ["*full =",{"boxes":3,"loose":0,"live":true,"focus":"boxes"},"商是 3。通过 full 写入 boxes。"]
  - ["*rest =",{"boxes":3,"loose":2,"live":true,"focus":"loose"},"余数是 2。通过 rest 写入 loose。"]
  - ["printf(\"%d %d",{"boxes":3,"loose":2,"out":"3 2"},"pack 返回。main 中的两个整数保留了结果。"]
---

# 指针传参

20 件货，每箱 6 件，能装满 3 箱，还剩 2 件。调用 `pack(20, 6, &boxes, &loose)`，让函数把两个结果分别写进 `boxes` 和 `loose`。

## 按值传递

C 调用函数时会复制参数的值。若传入整数 `boxes`，函数改动的是副本。传入 `&boxes`，函数复制的就是地址。通过这个地址，函数能改写 `main` 中的 `boxes`。

<!-- demo -->

## 参数对应

参数按位置配对。前两个提供数字，后两个指定结果写到哪里，叫作**输出参数**。

| 调用时传入 | 函数参数 | 作用 |
| --- | --- | --- |
| `20` | `int items` | 总件数 |
| `6` | `int capacity` | 每箱容量 |
| `&boxes` | `int *full` | 通过 `*full` 把商 3 写进 `boxes` |
| `&loose` | `int *rest` | 通过 `*rest` 把余数 2 写进 `loose` |

第一次写入后，`loose` 仍为 0。第二次写入才把它改成 2。

`void` 表示函数没有返回值。调用结束时局部指针 `full` 和 `rest` 失效，`main` 里的两个整数仍在，所以能打印出 `3 2`。

<!-- examples -->

## 易错点

总件数应非负，容量必须大于零。两个指针都要指向有效、可写的整数，不能传 `NULL`。从键盘输入时，先确认读齐了数据，再检查范围。

若两个输出参数都传 `&boxes`，会发生什么？先按原顺序写入，再选“同一地址”对比。

<section id="practice" class="trace practice" data-lab="pack" aria-label="试着让两个指针指向同一个整数" data-search-exclude></section>

??? question "为什么同一地址会得到 2 0？"
    商 3 先写进 `boxes`，随后被余数 2 覆盖。`loose` 从未被写入，仍为 0。

## 练习

改成 24 件，每箱 8 件。打印整箱数、散件数和反推的总件数。再试 5 件。最后恢复原例，互换两个输出地址。

??? tip "写完再核对"
    调用 `pack(24, 8, &boxes, &loose);`，打印 `boxes`、`loose` 和 `boxes * 8 + loose`，得到 `3 0 24`。换成 5 件得到 `0 5 5`。

    `pack(20, 6, &loose, &boxes);` 把商和余数写反了。按原顺序打印得到 `2 3`，反推为 `2 * 6 + 3 = 15`，和 20 对不上。

下一章看[动态内存](memory.md)由谁申请、何时释放。
