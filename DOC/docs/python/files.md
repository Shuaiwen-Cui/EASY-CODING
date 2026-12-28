---
chapter: 12
output: '2 north'
steps:
  - ['with TemporaryDirectory', '目录=临时|*状态=已创建', '在系统临时目录下创建一个独立的工作目录。']
  - ['path = Path', '目录=临时|*文件名=notes.txt', '把目录和文件名拼成路径，还没有写文件。']
  - ['path.write_text', '文件名=notes.txt|*写入=两行', '把两个方向分别写在一行，并自动关闭文件。']
  - ['text = path.read_text', '编码=UTF-8|*text=north↵south↵', '按写入时的编码读回整段文字。']
  - ['lines = text.splitlines', '*行数=2|首行=north', '按换行位置拆分，得到两项。']
  - ['print(len(lines)', '临时目录=已清理|*输出=2 north', '离开缩进块后，读入内存的列表仍然可用。']
---

# 文件读写

把 `north` 和 `south` 分两行写进文件，怎样读回行数和首行？

<!-- demo -->

## 临时目录

`TemporaryDirectory()` 创建临时目录，`as folder` 取得目录名。`Path(folder) / "notes.txt"` 拼出文件路径。

`write_text` 写入文字，`\n` 表示换行。`read_text` 一次读回整个文件。两者都会自动关闭文件，读写都用 `encoding="utf-8"`。

`splitlines()` 按行拆分并去掉换行符。末尾换行不会多出一项。离开 `with` 代码块后，临时目录和文件会被清理，内存里的 `lines` 仍能打印。

<!-- examples -->

## 易错点

对同一路径再次调用 `write_text` 会覆盖上次内容。需要多行时，先把文字拼好再写入。练习时把文件留在临时目录中。

## 练习

在两个方向之间插入一个空行，再打印总行数和最后一行。空行会被保留下来吗？试着打印整个 `lines` 列表核对。

??? tip "写完再核对"
    写入 `"north\n\nsouth\n"`，列表的第二项是空字符串。把输出改为 `print(len(lines), lines[-1])`，得到 `3 south`。
