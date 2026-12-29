from collections import namedtuple  # 把编号、目的地和重量组成一条包裹记录

Package = namedtuple("Package", ["id", "destination", "weight"])
packages = [
    Package("A07", "South", 3),
    Package("B02", "North", 5),
    Package("C15", "East", 4),
]

if not packages:
    print("no data")
else:
    # 只比较重量，选中时保留整条记录。
    best = packages[0]
    for i in range(1, len(packages)):
        current = packages[i]
        if current.weight > best.weight:
            best = current

    print(best.id, best.destination, best.weight)
