---
chapter: 21
output: |-
    8.33
    invalid
    invalid
steps:
  - ['if __name__', '运行方式=直接运行|*入口=main', '直接运行这个文件时调用主函数。']
  - ['result = average', '*text=7 8 10|digits=2', '按位置传入第一行，再用参数名指定保留两位小数。']
  - ['values = [', '*values=7 8 10|元素数=3', '空白分隔的三段文字都能转换成整数。']
  - ['return round', '合计=25|项数=3|*返回=8.33', '先求平均值，再按指定的小数位数舍入。']
  - ['print("invalid")', '输入=4 x|*异常=ValueError', '第二行的 x 无法转为整数，捕获异常后继续下一轮。']
  - ['print("invalid")', '输入=空行|*输出=invalid', '空列表无法求平均值，统计模块抛出的异常也属于 ValueError。']
---

# 模块与异常

一行测量记录混入字母或整行空白，怎样跳过坏数据，继续计算下一行的均值？

<!-- demo -->

## 按行处理

`from statistics import mean` 导入求均值的函数。`average` 负责把文字转成数字。参数表中单独的星号要求后续参数按名字传入。`digits=1` 默认保留一位小数。

`try` 里调用 `average`。字母不能转成整数，`int` 抛出 `ValueError`。空行让 `mean` 收到空列表，抛出的 `StatisticsError` 是 `ValueError` 的子类。两者都由同一个 `except` 捕获。成功时才执行 `else` 里的打印语句。

`if __name__ == "__main__":` 让脚本直接运行时调用 `main`。从别处导入模块时，示例循环不会自动执行。

<!-- examples -->

## 易错点

`average(line, 2)` 会报 `TypeError`，要写成 `average(line, digits=2)`。只捕获预期的数据错误，避免掩盖调用错误。

## 练习

让程序使用默认的小数位数，再加一行有效记录 `"2 3"` 放在空行之后。检查最后一行能否正常输出。

??? tip "写完再核对"
    调用改为 `average(line)`，输入列表末尾加上 `"2 3"`。四行结果依次为 `8.3`、`invalid`、`invalid`、`2.5`。每轮都有自己的异常处理，前一行出错不会跳过后一行。
