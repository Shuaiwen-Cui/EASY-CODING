---
chapter: 22
output: |-
    Ann 2
    Bo 1
steps:
  - ['ann = Basket', '*主人=Ann|件数=0', '创建第一个购物篮，初始化一张新的空清单。']
  - ['bo = Basket', 'Ann=0 件|*Bo=0 件', '再创建一个购物篮，得到另一张清单。']
  - ['ann.add("tea")', '*Ann=tea|Bo=空', '这次调用中 self 指向 Ann 的购物篮。']
  - ['ann.add("rice")', '*Ann=tea, rice|Bo=空', '往同一个购物篮里再添加一件商品。']
  - ['bo.add("milk")', 'Ann=2 件|*Bo=1 件', '接收调用的对象换成 Bo 的购物篮。']
  - ['print(ann.owner', '*输出=Ann 2|Bo=1 件', '读取名字并调用 count，先显示第一位顾客的商品数。']
---

# 类与实例

两位顾客都调用 `add`，怎样让茶和牛奶进入各自的购物篮？

<!-- demo -->

## 初始化实例

`class Basket:` 定义类，类里的函数称为方法。运行 `Basket("Ann")` 时，Python 创建实例，再调用 `__init__` 初始化它。`self` 接收这个实例，`owner` 接收姓名。

`self.owner = owner` 保存顾客姓名。`self.items = []` 每次创建新列表，因此 Ann 和 Bo 各有一份清单。

调用 `ann.add("tea")` 时，`self` 指向 `ann`，`item` 接收 `"tea"`。调用 `bo.add("milk")` 时，`self` 指向 `bo`。`count()` 返回对应清单的长度。

<!-- examples -->

## 易错点

把 `items = []` 写到类的第一层缩进，删掉 `__init__` 里的 `self.items = []`，两个实例就会共用一个列表。要在初始化时为每个实例单独创建列表。

## 练习

给购物篮增加一个 `clear` 方法，让 Ann 结账后清空篮子。保持 Bo 的购物篮不变，再运行原有的两条输出语句。

??? tip "写完再核对"
    在类里与 `add` 对齐写 `def clear(self):`，下一行多缩进一层，写 `self.items.clear()`。打印前调用 `ann.clear()`，两行结果是 `Ann 0` 和 `Bo 1`。
