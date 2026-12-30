def max_depth(text):
    stack = []
    deepest = 0
    for char in text:
        if char == "(":
            stack.append(char)
            deepest = max(deepest, len(stack))
        elif char == ")" and stack:
            stack.pop()
        else:
            return "invalid"

    # 还有左括号没配对，也不合法。
    if stack:
        return "invalid"
    return deepest


print(max_depth("(()())"))
