---
chapter: 22
output: '20 10'
steps:
  - ['int a = charge', '*传入=普通票|参数类型=Ticket 引用', '第一次用普通票调用同一个计费函数。']
  - ['return 20;', '实际类型=Ticket|*票价=20', '普通票使用基类里的价格实现。']
  - ['int b = charge', '*传入=学生票|参数类型=Ticket 引用', '第二次传入学生票，参数的声明没有变化。']
  - ['return 10;', '实际类型=StudentTicket|*票价=10', '虚函数根据对象的实际类型调用学生票的实现。']
  - ['std::cout << a', '普通票=20|*学生票=10', '同一个计费入口得到了两种价格。']
---

# 继承与多态

普通票 20 元，学生票 10 元。同一个 `charge` 函数怎样按票种收钱？

<!-- demo -->

## 基类引用

`StudentTicket : public Ticket` 表示学生票公开继承普通票类型。`charge(const Ticket& ticket)` 通过只读引用接收两种票，调用 `ticket.price()` 取价。`price()` 后的 `const` 允许通过只读引用查询。

## 虚函数

基类把 `price` 声明为 `virtual`，程序根据实际票种选择实现。派生类用 `override` 覆盖它，漏写末尾的 `const` 会触发编译错误。虚析构函数保证通过基类指针销毁派生对象时能正确清理。

<!-- examples -->

## 易错点

参数改为 `Ticket ticket`，传入学生票时只复制基类部分，两个价格都变成 20。这叫对象切片。改回引用再核对。

## 练习

仿照学生票定义一种 `ChildTicket`，价格为 5。保持 `charge` 的函数体不变，增加一次调用并打印三个价格。

??? tip "写完再核对"
    让 `ChildTicket` 公开继承 `Ticket`，在 `public:` 下写 `int price() const override { return 5; }`。创建 `ChildTicket child;`，第三次调用 `charge(child)`，结果为 `20 10 5`。
