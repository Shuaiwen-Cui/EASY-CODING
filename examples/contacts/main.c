#include <stdio.h>  // puts 逐行输出查询结果
#include <string.h>  // strcmp 比较两个联系人姓名是否相同

enum { CAPACITY = 8 };

struct Contact {
    const char *name;
    const char *phone;
};

struct Book {
    struct Contact items[CAPACITY];
    int count;
};

// 未找到时返回 count，恰好是新增联系人的位置。
int find(const struct Book *book, const char *name) {
    for (int i = 0; i < book->count; i++) {
        if (strcmp(book->items[i].name, name) == 0) {
            return i;
        }
    }
    return book->count;
}

// 本例的姓名和号码都来自字符串字面量，程序结束前一直有效。
int save(struct Book *book, const char *name, const char *phone) {
    int i = find(book, name);
    if (i == book->count) {
        if (book->count == CAPACITY) {
            return 0;
        }
        book->items[i].name = name;
        book->count++;
    }
    book->items[i].phone = phone;
    return 1;
}

const char *lookup(const struct Book *book, const char *name) {
    int i = find(book, name);
    return i == book->count ? "missing" : book->items[i].phone;
}

void erase(struct Book *book, const char *name) {
    int i = find(book, name);
    if (i < book->count) {
        book->count--;
        book->items[i] = book->items[book->count];
    }
}

int main(void) {
    struct Book book = {0};
    if (!save(&book, "Ann", "018") ||
        !save(&book, "Bo", "027") ||
        !save(&book, "Ann", "019")) {
        return 1;
    }
    puts(lookup(&book, "Ann"));
    erase(&book, "Bo");
    puts(lookup(&book, "Bo"));
    return 0;
}
