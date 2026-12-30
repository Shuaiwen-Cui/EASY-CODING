readings = [4, -1, 3, 0, 9]
i = 0
count = 0
total = 0

while i < len(readings):
    value = readings[i]
    # 先推进下标，跳过坏读数时才不会重复读取。
    i += 1
    if value == 0:
        break
    if value < 0:
        continue
    count += 1
    total += value

print(count, total)
