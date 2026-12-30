class Basket:
    def __init__(self, owner):
        self.owner = owner
        self.items = []

    def add(self, item):
        self.items.append(item)

    def count(self):
        return len(self.items)


ann = Basket("Ann")
bo = Basket("Bo")
ann.add("tea")
ann.add("rice")
bo.add("milk")

print(ann.owner, ann.count())
print(bo.owner, bo.count())
