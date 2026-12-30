# 02 条件判断
# 教程：../../../DOC/docs/python/conditions.md

import sys

def main():
    
    temp = float(input("Input the temperature:"))
    
    if temp >= 30:
        print("Hot!")
    else:
        print("Cold!")


if __name__ == "__main__":
    main()
