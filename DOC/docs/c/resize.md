---
chapter: 19
output: '8 13 21'
diagram: resize
steps:
  - ["int *data =",{"phase":"old","block":"A","cells":[null,null]},"申请成功。data 指向 A，容量为 2。"]
  - ["data[0] =",{"phase":"old","block":"A","cells":[8,null],"i":0},"把 8 写到下标 0。第二格仍未初始化。"]
  - ["data[1] =",{"phase":"old","block":"A","cells":[8,13],"i":1},"把 13 写到下标 1。此时还不能写 data[2]。"]
  - ["int *grown =",{"phase":"result","block":"B","cells":[8,13,null]},"模拟搬迁成功。grown 收到新地址 B，前两项保留。"]
  - ["if (!grown)",{"phase":"check","block":"B","cells":[8,13,null]},"grown 非空，跳过失败分支。旧指针已失效。"]
  - ["data = grown;",{"phase":"adopt","block":"B","cells":[8,13,null]},"用 grown 更新 data，两个指针指向同一块空间。"]
  - ["data[2] =",{"phase":"write","block":"B","cells":[8,13,21],"i":2},"第三格已分配。把 8 + 13 的结果写入下标 2。"]
  - ["printf(\"%d %d %d",{"phase":"read","block":"B","cells":[8,13,21],"out":"8 13 21"},"三项都已初始化，可以打印。"]
  - ["free(data); /* done */",{"phase":"free","out":"8 13 21"},"释放 B 一次即可。不能再执行 free(grown)。"]
---

# 内存扩容

两个位置已经存了 8 和 13。要追加 21，先用 `realloc` 扩到三个整数。只有扩容成功，才能写 `data[2]`。

<!-- demo -->

## 申请总大小

`realloc(data, 3 * sizeof *data)` 的第二个参数是**调整后的总字节数**。若每个整数占 4 字节，从两项扩到三项就要传 12。只传 4，调整成功后就只剩一项。

## 检查返回值

先用临时指针 `grown` 接收返回值，再检查 `if (!grown)`，也就是 `grown == NULL`。这里申请的大小大于零。

直接写 `data = realloc(data, ...);` 有风险。失败时 `NULL` 会覆盖原地址，若没有其他副本，就无法释放原空间。

## 扩容结果

切换三种结果。刚执行完 `realloc`，哪个指针能读到 13？

<section id="practice" class="trace practice" data-lab="resize" aria-label="比较三种扩容结果" data-search-exclude></section>

| 结果 | 刚返回时可用 | 下一步 |
| --- | --- | --- |
| 原址成功 | `grown` | 更新 `data`，写入 21 |
| 搬迁成功 | `grown` | 更新 `data`，写入 21 |
| 申请失败 | 原来的 `data` | 保留或释放原空间，不写第三项 |

扩容成功后，原动态对象的生命周期就结束了。即使地址看起来没变，也不能再读取、比较或释放旧指针。若之前保存了 `int *second = data + 1;`，更新 `data` 后还要重新执行 `second = data + 1;`。

<!-- examples -->

## 易错点

示例中两条 `free(data);` 不会同时执行。失败分支释放后立刻返回。成功时 `data` 和 `grown` 指向同一块空间，最后只释放一次。

## 练习

1. 扩到四个整数。从第三项开始，每项等于前两项的和。
2. 在练习副本里把申请语句替换为 `int *grown = NULL;` 模拟失败。释放前打印原来的两项，还会写第三项吗？

??? tip "写完再核对"
    总大小改成 `4 * sizeof *data`。算出 21 后写 `data[3] = data[1] + data[2];`，打印四项得到 `8 13 21 34`。

    在失败分支的 `free(data);` 前加 `printf("%d %d\n", data[0], data[1]);`，看到 `8 13`。程序随后释放空间并返回 1，不会写第三项。
