---
chapter: 17
output: |-
    1 Bo 95
    2 Ada 82
    3 Cy 71
    248 True True
steps:
  - ['pairs = zip', '成绩=82 95 71|*名字=Ada Bo Cy', '准备把两个列表中对应位置的分数和名字配成一对。']
  - ['ranking = sorted', '*第 1 名=Bo 95|第 2 名=Ada 82|第 3 名=Cy 71', '生成配对后按分数从高到低排列。']
  - ['print(rank', '*rank=1|name=Bo|score=95', '从序号 1 开始，先打印分数最高的同学。']
  - ['total = sum', '人数=3|*total=248', '把全部原始分数相加。']
  - ['high = any', '达到九十分=Bo|*high=True', '至少有一人达到九十分，判定成立。']
  - ['passed = all', '最低分=71|*passed=True', '所有人的分数都达到六十分。']
---

# 内置函数

姓名和成绩分别保存在两列。怎样按成绩排名，又不把分数配错人？

<!-- demo -->

## 配对与排序

`zip(scores, names)` 按位置把分数和姓名配对。`sorted` 返回排序后的新列表。分数在前，`reverse=True` 让高分排在前面，同分时按姓名逆序排列。

`enumerate(ranking, start=1)` 从 1 开始编号。`rank` 接收序号，`(score, name)` 拆出成绩和姓名。

## 汇总成绩

`sum` 求总分。`any` 遇到第一个达到 90 分的成绩就返回真。`all` 遇到第一个不及格的成绩就返回假。生成器按需提供判断结果。

<!-- examples -->

## 易错点

`zip` 在较短的一列用完时停止。三人只有两份成绩时，最后一个名字会消失。配对前应核对两列长度。

## 练习

把最后一位同学的分数改成 58。保留原来的排名和汇总，再用一行代码统计及格人数。

??? tip "写完再核对"
    用 `print(sum(1 for score in scores if score >= 60))`，结果为 `2`。原来的汇总行变成 `235 True False`，因为仍有一人超过九十分，但已有一人未及格。
