---
chapter: 15
output: '21 21'
diagram: pointers
steps:
  - ["int reading =",{"reading":18,"focus":"reading"},"reading 存 18。A 代表它的地址。"]
  - ["int *p =",{"reading":18,"p":"A","focus":"p"},"p 存地址 A，*p 读到 A 处的 18。"]
  - ["int before =",{"reading":18,"p":"A","before":18,"focus":"before"},"把 18 复制到 B。p 仍然指向 A。"]
  - ["*p = before",{"reading":21,"p":"A","before":18,"focus":"reading"},"先算 18 + 3，再沿 p 把 21 写到 A。"]
  - ["printf(\"%d %d",{"reading":21,"p":"A","before":18,"focus":"reading","out":"21 21"},"reading 和 *p 都读 A，所以输出两个 21。"]
---

# 指针

**指针保存地址。** 若 `p` 指向整数 `reading`，给 `*p` 赋值就能改写 `reading`。

## 值与地址

执行 `int reading = 18;` 后，`reading` 的值是 18，`&reading` 是它的地址。用 `int *p = &reading;` 定义指向这个整数的指针。

图中 A 是 `reading` 的地址，B 是副本 `before` 的地址。两个整数都等于 18 时，`p` 仍只指向 A。

<!-- demo -->

## 读写指针

声明中的 `*` 表示指针类型。表达式中的 `*p` 表示访问 `p` 指向的对象，叫作**解引用**。

| 写法 | 作用 |
| --- | --- |
| `int *p = &reading;` | 定义指针，保存 A |
| `int before = *p;` | 读取 A 处的 18，复制到 B |
| `*p = before + 3;` | 把 21 写到 A，B 仍为 18 |
| `p = &before;` | 把指向改为 B，两个整数都不变 |

原程序只执行前三行，所以 `reading` 和 `*p` 都是 21。最后一行留给练习。

如果符号两边都有运算对象，含义就不同。`3 * 4` 是乘法，`flags & mask` 是按位与。

<!-- examples -->

## 易错点

局部声明 `int *p;` 没有给指针初值。暂时没有目标时可写 `int *p = NULL;`。未初始化的指针和空指针都不能解引用。写入前必须指向仍然有效、可写的整数。

## 改变指向

先让 `p` 从 A 改指向 B，再通过 `*p` 写入新值。观察哪个动作会改变整数。

<section id="practice" class="trace practice" data-lab="pointer" aria-label="试着改变指针的指向" data-search-exclude></section>

## 练习

在 `int before = *p;` 后插入 `p = &before;`，保留加法。把输出改成 `printf("%d %d %d\n", reading, before, *p);`，预测三个值。

??? tip "写完再核对"
    输出 `18 21 21`。加法把 21 写进了 `before`。在改指向前后分别打印 `printf("%d\n", p == &reading);`，结果从 1 变成 0。

下一章用[数组传参](pointer-array.md)练习从指定地址开始读取多个整数。
