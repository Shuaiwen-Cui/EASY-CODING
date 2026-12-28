stock = 5
rejected = 0

for change in [-2, 4, -8, -1]:
    after = stock + change
    if after < 0:
        # 拒绝整单，库存保持原值。
        rejected += 1
        continue
    stock = after

print(stock, rejected)
