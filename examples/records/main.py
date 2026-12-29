from collections import namedtuple  # 用书名和页数定义图书记录

Book = namedtuple("Book", ["title", "pages"])
first = Book("Orbits", 96)
second = Book(title="Tides", pages=120)

longer = first
if second.pages > first.pages:
    longer = second

print(longer.title, longer.pages)
