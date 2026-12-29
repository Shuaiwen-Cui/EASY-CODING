import sys  # 从标准输入读取一行设备编号和读数

offset = 3
fields = sys.stdin.readline().split()

if len(fields) != 2:
    print("invalid")
else:
    # 编号保留原来的文字，只把读数转成整数。
    device, text = fields
    try:
        reading = int(text)
    except ValueError:
        print("invalid")
    else:
        print(device, reading + offset)
