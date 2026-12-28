---
chapter: 11
output: |-
  A 12
  B 6
steps:
  - ['struct Item order =', '*编号=A|件数=4|单价=3', '用一个结构体把第一件商品的三个字段放在一起。']
  - ['int cost =', '件数=4|单价=3|*金额=12', '点号选中对应成员，数量乘以单价得到金额。']
  - ['order = second;', '*编号=B|件数=2|单价=3', '结构体赋值一次复制所有成员，当前订单换成了 B。']
  - ['cost = order.price', '编号=B|件数=2|*金额=6', '读取新订单的字段，重新计算得到 6。']
---

# 结构体

用结构体把商品代号、件数和单价放在一起。执行 `order = second;`，就能一次复制三个字段。

<!-- demo -->

## 定义与访问

`struct Item { ... };` 定义记录类型。`char code` 存一个字符，两个 `int` 分别存件数和单价。右花括号后要加分号。

`struct Item order = {'A', 4, 3};` 按声明顺序填写三个字段。单字符用单引号，打印时用 `%c`。

用点号访问成员。`order.quantity * order.price` 得到金额 12。复制第二条记录后，修改 `order.quantity` 不会影响 `second.quantity`。

<!-- examples -->

## 易错点

`cost` 单独保存上次计算的金额。换订单后要重新计算，否则商品 B 仍会显示 12。

## 练习

复制第二条订单后，给当前订单加购 3 件。打印新金额，再检查 `second` 中的件数。

??? tip "写完再核对"
    复制后、重算前写 `order.quantity += 3;`。当前订单有 5 件，金额为 15。`printf("%d\n", second.quantity);` 仍输出 2。
