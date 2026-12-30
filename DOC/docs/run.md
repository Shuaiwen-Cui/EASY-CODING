# 运行指南

从 [C](c/variables.md)、[C++](cpp/variables.md) 或 [Python](python/variables.md) 第一课复制代码，也可以[下载全部示例](examples.zip)。

## 保存代码

| 语言 | 文件名 | 工具 |
| --- | --- | --- |
| C | `main.c` | C11 编译器 |
| C++ | `main.cpp` | C++17 编译器 |
| Python | `main.py` | Python 3.9 或以上 |

用 UTF-8 保存文件。在 VS Code 中打开文件所在的文件夹，选择 **终端 → 新建终端**。输入 `ls`，确认能看到文件名。

??? tip "找不到文件？"
    用 `pwd` 查看当前目录，用 `cd` 进入代码所在目录。例如 Windows PowerShell 中执行 `cd "D:\easy-practice"`，macOS 或 Linux 中执行 `cd "$HOME/easy-practice"`。路径换成自己的。

??? tip "安装工具"
    只装所选语言需要的工具。

    - **Python**　从 Python 官网或系统包管理器安装 Python 3。
    - **Windows**　用 Visual Studio Installer 安装“使用 C++ 的桌面开发”，或用 MSYS2 安装 MinGW-w64 GCC 并将工具链的 `bin` 目录加入 `Path`。
    - **macOS**　运行 `xcode-select --install` 安装命令行工具。
    - **Linux**　安装 GCC 和 G++。Ubuntu 和 Debian 可安装 `build-essential`。

## 运行命令

选系统和语言。Python 直接运行。C 和 C++ 先编译，**编译成功后再运行最后一行**。

=== "Windows"

    在 PowerShell 中执行。

    === "C"

        ```powershell
        gcc -std=c11 -Wall -Wextra main.c -o main.exe
        .\main.exe
        ```

    === "C++"

        ```powershell
        g++ -std=c++17 -Wall -Wextra main.cpp -o main.exe
        .\main.exe
        ```

    === "Python"

        ```powershell
        python main.py
        ```

        只有 `py` 启动器时，运行 `py -3 main.py`。

    ??? tip "使用 Visual Studio 编译器"
        打开 **Developer PowerShell for VS**，进入代码目录。按语言选择一组命令。

        **C**

        ```powershell
        cl /nologo /utf-8 /std:c11 main.c
        .\main.exe
        ```

        **C++**

        ```powershell
        cl /nologo /utf-8 /std:c++17 /EHsc main.cpp
        .\main.exe
        ```

=== "macOS / Linux"

    === "C"

        ```bash
        cc -std=c11 -Wall -Wextra main.c -o main
        ./main
        ```

    === "C++"

        ```bash
        c++ -std=c++17 -Wall -Wextra main.cpp -o main
        ./main
        ```

    === "Python"

        ```bash
        python3 main.py
        ```

## 核对输出

第一课不用输入，运行后应看到 `18 21`。把 `18` 改成 `20`，保存后重跑，结果应为 `20 23`。C 和 C++ 需重新编译。

有**示例输入**时，先启动程序，再粘贴数据并按回车。

| 课程 | 输入 | 输出 |
| --- | --- | --- |
| [C](c/input.md) / [C++](cpp/input.md) | `6 7` | `42` |
| [Python](python/input.md) | `3 12` | `Total 36` |

## 机考自测 { #exam }

在完整仓库的根目录打开终端，首次运行先用 `python -m pip install -r DOC/requirements.txt` 安装读取题目所需的站点依赖。C 和 C++ 还需要上面的编译工具。

在 [C](outline.md#c-exam)、[C++](outline.md#cpp-exam) 或 [Python](outline.md#python-exam) 的机考专项中选题，打开题目给出的 `Exercise` 文件，完成主程序并保存。下面三条命令任选一条，最后一个数字是本语言的机考题号（1～10）。例如第 6 题练习整行读取。

~~~sh
python tests/check_examples.py --exam c 6
python tests/check_examples.py --exam cpp 6
python tests/check_examples.py --exam python 6
~~~

脚本会在临时目录编译或运行你的程序，每组测试单独启动，自动提供标准输入。第 1 组是页面样例，随后检查边界情况。第一处不匹配会显示输入、预期和实际输出。看到 `'7 \n'` 和 `'7\n'`，说明前者多了一个空格。空字符串 `''` 表示完全没有输出，`'\n'` 表示一个空行。

自测对应原题。做“再练一次”的变式时，按上面的运行命令手动输入数据并核对。

## 示例包

解压后先选语言目录 `c`、`cpp` 或 `python`，再按章号找文件。

- `lessons` 存语言课示例，含各语言最后 10 章的机考题。编程基础前 5 章也用这里的代码。
- `basics` 存编程基础第 6～39 章的示例。

每个目录都有原始预期输出 `output.txt`。需要输入的示例另附 `input.txt`。

??? tip "从 input.txt 读取"
    进入示例目录，编译完成后按语言运行。第二行显示预期输出。

    === "Windows"

        **C / C++**

        ```powershell
        Get-Content .\input.txt | .\main.exe
        Get-Content .\output.txt
        ```

        **Python**

        ```powershell
        Get-Content .\input.txt | python main.py
        Get-Content .\output.txt
        ```

    === "macOS / Linux"

        **C / C++**

        ```bash
        ./main < input.txt
        cat output.txt
        ```

        **Python**

        ```bash
        python3 main.py < input.txt
        cat output.txt
        ```

## 常见问题

| 现象 | 检查方法 |
| --- | --- |
| 找不到命令 | 用 `python --version`、`gcc --version` 或 `g++ --version` 检查工具。刚安装后重开终端 |
| 找不到源文件 | 用 `ls` 核对目录和扩展名，留意 `main.py.txt` |
| 不支持 `-std` 或 `/std` | 检查编译器及其支持的语言版本 |
| 光标停在空行 | 检查是否还在等输入。按 `Ctrl+C` 可中断 |
| 仍显示旧结果 | 先保存，再确认编译成功，避免误跑旧程序 |

能运行但结果不对，见[调试与测试](basics/debug.md)。
