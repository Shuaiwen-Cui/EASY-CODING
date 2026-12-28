---
chapter: 15
output: |-
    A E
    B C D
    D C B
steps:
  - ['route = [', '起点=A|*全程=A B C D E', '按去程顺序列出五个站点。']
  - ['*stops, end', 'start=A|*stops=B C D|end=E', '解包时给首尾各留一项，中间三项收入列表。']
  - ['outbound = route', '起始下标=1|结束边界=4|*outbound=B C D', '切片从下标 1 取到 3，到 4 就停。']
  - ['inbound = stops', 'stops=B C D|*inbound=D C B', '步长为负一，倒着取中间三站。']
  - ['print(*inbound)', 'inbound=D C B|*输出=D C B', '展开这张列表，按返程顺序打印站名。']
---

# 切片与解包

班车从 A 开到 E，怎样取出起点、终点，再倒序打印中途站？

<!-- demo -->

## 拆出首尾

`start, *stops, end = route` 把首尾两项分给 `start` 和 `end`。带星号的 `stops` 收集其余项，得到一个新列表。只有两站时，`stops` 为空。

## 切片步长

`route[1:4]` 取下标 1、2、3。`route[1:-1]` 从下标 1 取到末站之前，适合长度会变化的线路。

`stops[::-1]` 的步长是 −1，得到倒序列表，原顺序不变。`print(*inbound)` 把每一站展开成单独的打印参数。

<!-- examples -->

## 易错点

少写一个冒号，`stops[:-1]` 就变成正向取最后一项之前的内容。中途站 B、C、D 只剩 B、C。

## 练习

在 D 和 E 之间增加一站 X。只改去程切片，让它始终包含全部中途站。再把线路缩短成只有 A 和 E 两站，想想最后两个打印语句会显示什么。

??? tip "写完再核对"
    改成 `outbound = route[1:-1]`，去程中途站是 `B C D X`，返程是 `X D C B`。只有两站时两张列表都为空，两个 `print` 各打印一个换行。
