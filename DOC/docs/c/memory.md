---
chapter: 18
output: '1 4 9'
diagram: memory
steps:
  - ["size_t count =",{"phase":"plan"},"count 是整数个数。此时还没申请空间。"]
  - ["int *squares =",{"phase":"allocate","block":"A","cells":[null,null,null]},"squares 收到地址 A。问号表示还没写入。"]
  - ["if (squares == NULL)",{"phase":"check","block":"A","cells":[null,null,null]},"检查是否为 NULL。失败就返回 1，成功才写入。"]
  - ["squares[i] =",{"phase":"write","block":"A","cells":[1,null,null],"i":0},"下标 0 写入 1 × 1。只有这一格能读。"]
  - ["squares[i] =",{"phase":"write","block":"A","cells":[1,4,null],"i":1},"下标 1 写入 2 × 2。前两格能读。"]
  - ["squares[i] =",{"phase":"write","block":"A","cells":[1,4,9],"i":2},"下标 2 写入 3 × 3。三格都能读。"]
  - ["printf(\"%d%c\"",{"phase":"read","block":"A","cells":[1,4,9],"i":0,"out":"1"},"进入第二个循环，打印 squares[0] 的值 1。"]
  - ["printf(\"%d%c\"",{"phase":"read","block":"A","cells":[1,4,9],"i":1,"out":"1 4"},"打印 squares[1] 的值 4。"]
  - ["printf(\"%d%c\"",{"phase":"read","block":"A","cells":[1,4,9],"i":2,"out":"1 4 9"},"打印 squares[2] 的值 9，换行。"]
  - ["free(squares);",{"phase":"free","out":"1 4 9"},"释放空间 A。不能再通过 squares 读写它。"]
---

# 动态内存

运行时才知道要存几个整数，可以用 `malloc` 申请空间。做一张平方表，存入 1、4、9，最后用 `free` 释放空间。

<!-- demo -->

## 指针与内存

`int *squares = malloc(count * sizeof *squares);` 涉及两个对象。

- 局部指针 `squares` 只保存地址。它和局部数组 `int table[3];` 都具有自动存储期，离开所在代码块时生命周期结束。
- `malloc` 申请的动态内存要主动释放。若丢掉唯一的地址，就无法再归还这块空间，造成内存泄漏。

常见实现把局部变量放在栈上，动态内存来自堆。本例由 `main` 负责申请和释放。

## 计算字节数

`malloc` 按字节申请。假设一个整数占 4 字节，一个指针占 8 字节。

| 表达式 | 值 | 含义 |
| --- | --- | --- |
| `count` | 3 | 元素个数 |
| `sizeof *squares` | 4 | 一个整数的字节数 |
| `count * sizeof *squares` | 12 | 需要的总字节数 |
| `sizeof squares` | 8 | 指针自身的字节数 |

这里 `sizeof *squares` 只看 `int` 类型，不会访问内存。若长度来自外部，要先限制范围，避免字节数乘法超出 `size_t` 的范围。

## 先写再读

申请失败会返回 `NULL`，程序直接退出。成功后，三个整数都还没有初值。问号表示尚未写入，不能当作 0。

第一个循环从下标 0 开始，逐项写入 `(i + 1)` 的平方。第二个循环才读取并打印。

<!-- examples -->

## 易错点

`int *p = squares + 1;` 指向第二项。不能用 `free(p);` 释放整块内存。应把起始地址交给 `free(squares);`，只释放一次。之后再通过 `p` 或 `squares` 读取原数据都会导致未定义行为。

## 检查读取

选“写好一项”，依次读下标 0、1、3，再选“已释放”读下标 0。每次先检查空间是否有效、下标是否越界、该项是否写过。

<section id="practice" class="trace practice" data-lab="memory" aria-label="判断动态空间中的位置能否读取" data-search-exclude></section>

## 练习

把 `count` 改成 5。算出申请字节数、最后一个下标和最后一个平方数。再把平方改成立方。

??? tip "写完再核对"
    若每个整数占 4 字节，共需 20 字节。下标 4 存入 25。改成 `squares[i] = n * n * n;` 后输出 `1 8 27 64 125`。若只有三项，检查循环上界是否写死了 3。

容量不足时，先[扩容](resize.md)，再写新元素。
