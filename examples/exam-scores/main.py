n = int(input())
printed = False
for _ in range(n):
    student_id, name, score = input().split(",")
    if int(score) >= 60:
        print(student_id, name)
        printed = True

if not printed:
    print("NONE")
