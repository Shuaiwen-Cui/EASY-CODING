class Node:
    def __init__(self, value):
        self.value = value
        self.next = None


head = Node("A")
head.next = Node("B")
head.next.next = Node("C")

# 先接住原来的后继，再改 A 的链接。
inserted = Node("X")
inserted.next = head.next
head.next = inserted

values = []
current = head
while current is not None:
    values.append(current.value)
    current = current.next

print(*values)
