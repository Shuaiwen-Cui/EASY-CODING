---
chapter: 7
output: 'Total 36'
stdin: '3 12'
steps:
  - ['line = input()', '来源=标准输入|*line=3 12', '读取一整行，移除末尾的换行符，保留中间的空格。']
  - ['= line.split()', '*count_text="3"|price_text="12"', '按空白分开，两个名字依次接收两段文字。']
  - ['count = int(', '*count=3|price_text="12"', '把第一段文字转成整数，得到票数。']
  - ['price = int(', 'count=3|*price=12', '把第二段文字也转成整数，得到单价。']
  - ['total = count', 'count=3|price=12|*total=36', '票数乘以单价，得到总价。']
  - ['print(f', 'total=36|*输出=Total 36', '把计算出的数字填进花括号所在的位置。']
---

# 输入输出

售票窗口输入 `3 12`，表示买三张票，每张 12 元。怎样算出总价？

<!-- demo -->

## 读取与转换

`input()` 读取一行文字，去掉末尾的换行。`line.split()` 按空白分开，连续几个空格也能处理。左侧两个名字依次接收两段文字。

这一行必须恰好有两项。少输或多输一项，拆分赋值时会报 `ValueError`，程序不会等待下一行。

分别用 `int` 把两项转为整数再相乘。`f"Total {total}"` 开头的 `f` 让 Python 计算花括号里的表达式，再把结果填进文字。

<!-- examples -->

## 易错点

单价若保留为字符串，`count * price_text` 会把 `"12"` 重复三次，打印出 `121212`。可以用 `type(price_text)` 检查类型。

## 练习

增加一项每张票的优惠金额。输入 `3 12 2` 表示三张票，原价每张十二元，每张减两元。保留原来的输出格式，试试在三个数之间多打几个空格。

??? tip "写完再核对"
    用 `count_text, price_text, discount_text = line.split()` 接收三项。保留前两次转换，再写 `total = count * (price - int(discount_text))`。输出为 `Total 30`。
