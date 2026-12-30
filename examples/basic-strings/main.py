device = "NODE-07"
p = device.find("-")

# 找不到分隔符时 p 为 -1。分隔符两边都要有内容。
if p <= 0 or p == len(device) - 1:
    print("invalid")
else:
    model = device[:p]
    number = device[p + 1:]
    print(model, number)
