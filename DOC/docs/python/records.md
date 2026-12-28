---
chapter: 11
output: 'Tides 120'
steps:
  - ['first = Book', '*书名=Orbits|页数=96', '按字段顺序填写第一本书的资料。']
  - ['second = Book', '*书名=Tides|页数=120', '第二次直接写出字段名，得到另一条记录。']
  - ['longer = first', '*longer=Orbits|页数=96', '暂时选中第一本书。']
  - ['if second.pages > first.pages:', '第二本=120|第一本=96|*比较结果=True', '只比较两本书的页数。120 大于 96，下一步才会换书。']
  - ['longer = second', '*longer=Tides|页数=120', '第二本书的页数更大，改为选中整条记录。']
  - ['print(longer', '选中=Tides|*输出=Tides 120', '从同一条记录里取出书名和页数。']
---

# 具名元组

比较两本书的页数后，怎样同时报出较厚那本的书名和页数？

<!-- demo -->

## 命名字段

普通元组 `("Orbits", 96)` 用 `first[1]` 取页数。标准库 `collections` 里的 `namedtuple` 可以给字段取名，直接写 `first.pages`。

`namedtuple("Book", ["title", "pages"])` 创建记录类型 `Book`。第一本按字段顺序填写，第二本写出字段名。

`if` 只比较两本书的 `pages`。120 大于 96，`longer = second` 让 `longer` 指向第二条完整记录，输出时能同时取出书名和页数。

<!-- examples -->

## 易错点

具名元组的字段不能直接改写。`first.pages = 132` 会报 `AttributeError`。要更正页数，可以重新创建一条记录。

## 练习

管理员把第一本书的页数更正为 132。保留原始录入的两行，在开始比较前用一行代码完成更正。再把两本书的页数设成相同，看看当前规则会选哪一本。

??? tip "写完再核对"
    在 `longer = first` 前加入 `first = Book(first.title, 132)`，输出 `Orbits 132`。如果改成 120 页，比较条件不成立，仍保留第一本书，输出 `Orbits 120`。
