from copy import deepcopy

plan = [["A", "B"], ["C"]]
alias = plan
shallow = plan.copy()
independent = deepcopy(plan)

alias[0].append("D")
shallow.append(["E"])

print(plan)
print(shallow)
print(independent)
