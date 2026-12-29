import re  # 检查整行是否为整数
from tempfile import TemporaryFile  # 创建临时文件，练习逐行读取数据

sample = "18\nbad\n21\n"
count = 0
total = 0
skipped = 0

with TemporaryFile(mode="w+", encoding="utf-8") as file:
    file.write(sample)
    # 写完后回到文件开头，逐行读取。
    file.seek(0)
    for line in file:
        text = line.strip()
        # 去掉首尾空白后，整行必须是整数，允许带正负号。
        if not re.fullmatch(r"[+-]?[0-9]+", text):
            skipped += 1
            continue
        total += int(text)
        count += 1

if count == 0:
    print("no data")
else:
    print(f"{total / count:.1f}", skipped)
