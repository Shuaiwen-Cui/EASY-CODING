def sum_to(n):
    if n <= 0:
        return 0  # 没有数需要相加。
    smaller = sum_to(n - 1)
    return n + smaller  # 子调用结束后，才做本层的加法。


answer = sum_to(4)
print(answer)
