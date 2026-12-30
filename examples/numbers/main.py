pieces = int("17", 16)
size = 0b100

ratio = pieces / size
boxes = pieces // size
left = pieces % size

print(pieces, ratio, boxes, left)
