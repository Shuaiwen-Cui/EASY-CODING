pieces = 10
capacity = 4

if pieces < 0 or capacity <= 0:
    print("invalid")
else:
    full = pieces // capacity
    left = pieces % capacity

    # 还有剩余零件时才多开一盒。
    boxes = full
    if left > 0:
        boxes += 1

    print(full, left, boxes)
