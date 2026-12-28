line = input()
count_text, price_text = line.split()
count = int(count_text)
price = int(price_text)

total = count * price
print(f"Total {total}")
