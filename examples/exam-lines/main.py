t = int(input())
for _ in range(t):
    line = input()
    letters = digits = spaces = 0
    for ch in line:
        if ch.isalpha():
            letters += 1
        elif ch.isdigit():
            digits += 1
        elif ch == " ":
            spaces += 1
    print(letters, digits, spaces)
