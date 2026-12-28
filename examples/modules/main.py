from statistics import mean


def average(text, *, digits=1):
    values = [int(item) for item in text.split()]
    return round(mean(values), digits)


def main():
    for line in ["7 8 10", "4 x", ""]:
        try:
            result = average(line, digits=2)
        except ValueError:
            print("invalid")
        else:
            print(result)


if __name__ == "__main__":
    main()
