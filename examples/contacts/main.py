contacts = {}

# 电话用字符串保存，开头的零才不会丢失。
contacts["Ann"] = "018"
contacts["Bo"] = "027"
contacts["Ann"] = "019"
print(contacts.get("Ann", "missing"))

del contacts["Bo"]
print(contacts.get("Bo", "missing"))
