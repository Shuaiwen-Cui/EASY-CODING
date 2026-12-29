from pathlib import Path  # 拼接便签文件的路径并读写文本
from tempfile import TemporaryDirectory  # 创建练习目录，退出时自动清理

with TemporaryDirectory() as folder:
    path = Path(folder) / "notes.txt"
    path.write_text("north\nsouth\n", encoding="utf-8")
    text = path.read_text(encoding="utf-8")
    lines = text.splitlines()

print(len(lines), lines[0])
