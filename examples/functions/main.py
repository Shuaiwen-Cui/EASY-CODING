def adjust(reading, offset):
    reading = reading + offset
    return reading


raw = 18
corrected = adjust(raw, 3)

print(raw, corrected)
