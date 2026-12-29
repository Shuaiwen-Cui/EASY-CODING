import csv  # 写入销售表，再按列名读取每笔交易
from collections import Counter  # 按商品累计销售额
from pathlib import Path  # 拼接销售表路径并打开文件
from tempfile import TemporaryDirectory  # 创建临时目录，用完自动清理销售表

rows = [
    ["item", "quantity", "price"],
    ["tea", 2, 6],
    ["rice", 3, 5],
    ["tea", 1, 6],
]

totals = Counter()
with TemporaryDirectory() as folder:
    path = Path(folder) / "sales.csv"
    with path.open("w", encoding="utf-8", newline="") as file:
        csv.writer(file).writerows(rows)

    with path.open("r", encoding="utf-8", newline="") as file:
        for row in csv.DictReader(file):
            item = row["item"]
            amount = int(row["quantity"]) * int(row["price"])
            totals[item] += amount

for item in sorted(totals):
    print(item, totals[item])
print("total", sum(totals.values()))
