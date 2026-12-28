import csv
from collections import Counter
from pathlib import Path
from tempfile import TemporaryDirectory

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
