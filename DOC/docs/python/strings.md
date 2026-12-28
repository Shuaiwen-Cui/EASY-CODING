---
chapter: 9
output: 'A-17: Green Tea'
steps:
  - ['clean = line.strip()', '首尾空格=已移除|*clean=a-17, Green Tea', '去掉整行两端的空白，保留逗号后的空格。']
  - ['= clean.split', '*code=a-17|name=" Green Tea"', '只按第一个逗号分成两段，品名前仍有一个空格。']
  - ['code = code.strip().upper', '*code=A-17|name=" Green Tea"', '去除货号两端的空白，把英文字母转为大写，数字和连字符保持原样。']
  - ['name = name.strip()', 'code=A-17|*name=Green Tea', '去掉品名前的空格，两个单词之间仍然有空格。']
  - ['print(f', 'code=A-17|*输出=A-17: Green Tea', '在货号和品名之间统一放一个冒号和一个空格。']
---

# 字符串

怎样把 `"  a-17, Green Tea  "` 整理成 `A-17: Green Tea`，保留品名中间的空格？

<!-- demo -->

## 切分与清理

`line.strip()` 去掉整行两端的空白，逗号后的空格还在。用 `print(repr(clean))` 可以看清空格。

`clean.split(",", 1)` 只按第一个逗号切分，品名里的额外逗号会保留。再对 `name` 调用 `strip()`，就能去掉品名开头的空格。

`code.strip().upper()` 先清理货号两端的空白，再把字母转成大写。品名保持原来的大小写。

<!-- examples -->

## 易错点

字符串不能原地修改。只写 `code.upper()` 会丢掉结果，要用 `code = code.upper()` 接住返回值。

## 练习

把输入行改成 `"  b-08 , Tea, Large  "`。要求货号大写，品名全部小写，同时保留品名内部的逗号和空格。试着在一次赋值中完成品名的两步处理。

??? tip "写完再核对"
    用 `name = name.strip().lower()`。先清理首尾，再把结果转小写，输出 `B-08: tea, large`。如果去掉切分次数限制，两个逗号会把整行分成三段，左边的两个名字就接不下了。
