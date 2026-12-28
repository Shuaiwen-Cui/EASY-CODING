def calculate(expression):
    parts = expression.split()
    if not parts or len(parts) % 2 == 0:
        return "invalid"

    try:
        result = int(parts[0])
        # 首个整数之后，每次读取一个符号和一个整数。
        for i in range(1, len(parts), 2):
            operator = parts[i]
            value = int(parts[i + 1])
            if operator == "+":
                result += value
            elif operator == "-":
                result -= value
            else:
                return "invalid"
    except ValueError:
        return "invalid"
    return result


print(calculate("12 - 5 + 3"))
