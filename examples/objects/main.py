from copy import deepcopy  # 复制整份行程，包括每天的站点列表

plan = [["A", "B"], ["C"]]
alias = plan
shallow = plan.copy()
independent = deepcopy(plan)

alias[0].append("D")
shallow.append(["E"])

print(plan)
print(shallow)
print(independent)
