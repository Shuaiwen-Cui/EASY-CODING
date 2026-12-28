---
chapter: 16
output: 'B 5 7'
steps:
  - ['jobs.push_back', '*队首=A|时长=2', '任务 A 从队尾进入。']
  - ['jobs.push_front', '*队首=B|队尾=A', '加急任务 B 从前面加入。']
  - ['auto [name, minutes]', '*任务=B|用时=5', '把队首的两个字段复制到有名字的变量中。']
  - ['jobs.pop_front', '已取出=B|*队首=A', '移除队首后，还可以使用刚才复制出来的名字和用时。']
  - ['auto report =', '任务=B|用时=5|*合计=7', '将本次要报告的三项信息打包。']
---

# 双端队列

普通任务 A 耗时 2 分钟，加急任务 B 耗时 5 分钟。怎样让 B 插队，并报告首项和总耗时？

<!-- demo -->

## 任务入队

`std::pair<std::string, int>` 把名称和分钟数组成一对。`first` 取名称，`second` 取耗时。

`std::deque` 支持两端操作。普通任务用 `push_back` 放到末尾，加急任务用 `push_front` 放到开头。

## 拆出字段

C++17 的结构化绑定 `auto [name, minutes] = jobs.front();` 复制队首记录，用两个名字访问字段。结果有三项，用 `std::make_tuple` 打包，再按原顺序拆开。

<!-- examples -->

## 易错点

改用 `auto&` 会直接引用队首。`pop_front()` 移除队首后，这些引用就失效了。再次读取队首前，要确保队列非空。

## 练习

把 B 也当成普通任务，改为追加到末尾。保持总耗时计算不变，预测三个输出。

??? tip "写完再核对"
    把 `jobs.push_front({"B", 5});` 改成 `jobs.push_back({"B", 5});`。先处理 A，耗时 2 分钟，合计仍为 7 分钟，输出 `A 2 7`。
