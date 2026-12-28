line = "  a-17, Green Tea  "
clean = line.strip()
code, name = clean.split(",", 1)
code = code.strip().upper()
name = name.strip()

print(f"{code}: {name}")
