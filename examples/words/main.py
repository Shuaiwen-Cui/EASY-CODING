import re  # 提取连续的英文字母作为单词

text = "Red, blue red! BLUE red."
counts = {}

# 只取连续的 ASCII 英文字母，字典保留首次插入的顺序。
for token in re.findall(r"[A-Za-z]+", text):
    word = token.lower()
    counts[word] = counts.get(word, 0) + 1

for word, count in counts.items():
    print(word, count)
