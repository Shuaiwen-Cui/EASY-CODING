class Node:
    def __init__(self, value):
        self.value = value
        self.left = None
        self.right = None


def preorder(node, order):
    if node is None:
        return
    # 先访问当前结点，再访问左、右子树。
    order.append(node.value)
    preorder(node.left, order)
    preorder(node.right, order)


root = Node(1)
root.left = Node(2)
root.right = Node(3)
root.left.right = Node(4)

order = []
preorder(root, order)
print(*order)
