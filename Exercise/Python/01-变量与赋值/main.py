# 01 变量与赋值
# 教程：../../../DOC/docs/python/variables.md


def main():
    
    temp = 16
    
    print("original temperature is %.2f °C" % temp)
    
    print(f"original temperature is {temp:.2f} °C")
    
    temp = temp - 5
    
    print(f"current temperature is {temp:.2f} °C")


if __name__ == "__main__":
    main()
