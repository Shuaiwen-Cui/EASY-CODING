---
chapter: 20
output: '0 72 100'
steps:
  - ['int low =', '*输入=-4|目标范围=0 到 100', '主程序调用限制百分比的函数。']
  - ['return 0; /* low */', '输入=-4|*返回值=0', '低于下限，函数返回 0。']
  - ['return value;', '输入=72|*返回值=72', '第二次调用的输入在范围内，原样返回。']
  - ['return 100;', '输入=125|*返回值=100', '第三次调用的输入超过上限，返回 100。']
  - ['printf("%d %d %d', '下限=0|有效值=72|*上限=100', '主程序收齐结果，按调用顺序输出。']
---

# 多文件编程

进度条只接受 0 到 100。把越界处理写进 `clamp_percent`，多个页面就能共用同一条规则。

<!-- demo -->

## 文件分工

`int clamp_percent(int value);` 声明参数和返回类型，函数体定义具体算法。有了前面的声明，`main` 就能调用定义在后面的函数。

单文件示例可以按注释拆成三个文件。

```text
progress/
├── percent.h    函数声明
├── percent.c    函数定义
└── main.c       调用和输出
```

两个 `.c` 文件开头都写 `#include "percent.h"`。`main.c` 还要保留 `#include <stdio.h>`。

<!-- examples -->

## 易错点

只编译 `main.c`，链接时会找不到函数定义。把两个源文件一起交给编译器，不要在 `main.c` 中直接包含 `percent.c`。

## 练习

新建 `progress` 文件夹，拆分后在该目录打开终端。编译成功后运行，确认输出 `0 72 100`。

| 环境 | 编译 | 运行 |
| --- | --- | --- |
| MSVC 开发者终端 | `cl /std:c11 main.c percent.c /Femain.exe` | `.\main.exe` |
| Windows GCC | `gcc -std=c11 main.c percent.c -o main.exe` | `.\main.exe` |
| macOS 或 Linux | `cc -std=c11 main.c percent.c -o progress` | `./progress` |

把上限改为 90，只需修改哪个文件？

??? tip "写完再核对"
    在 `percent.c` 中将 `value > 100` 改为 `value > 90`，对应的返回语句改成 `return 90;`。函数声明不变。重新编译运行后输出 `0 72 90`。
