def max_window_sum(values, width):
    if width < 1 or width > len(values):
        return "none"

    current = sum(values[:width])
    best = current
    for right in range(width, len(values)):
        # 先移出最左边的一项，再加入右侧的新项。
        current -= values[right - width]
        current += values[right]
        best = max(best, current)
    return best


print(max_window_sum([2, 1, 5, 1, 3], 3))
