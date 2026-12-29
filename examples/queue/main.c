#include <stdio.h>  // putchar 逐个输出出队的任务编号

enum { CAPACITY = 3 };

struct Queue {
    char data[CAPACITY];
    int head;
    int size;
};

int push(struct Queue *q, char task) {
    if (q->size == CAPACITY) {
        return 0;
    }
    int tail = (q->head + q->size) % CAPACITY;
    q->data[tail] = task;
    q->size++;
    return 1;
}

int pop(struct Queue *q, char *task) {
    if (q->size == 0) {
        return 0;
    }
    *task = q->data[q->head];
    q->head = (q->head + 1) % CAPACITY;
    q->size--;
    return 1;
}

int main(void) {
    struct Queue q = {0};
    if (!push(&q, 'A') || !push(&q, 'B') || !push(&q, 'C')) {
        return 1;
    }
    char task;
    while (pop(&q, &task)) {
        putchar(task);
        // A 已经出队，D 可以复用刚才腾出的位置。
        if (task == 'A' && !push(&q, 'D')) {
            return 1;
        }
        putchar(q.size ? ' ' : '\n');
    }
    return 0;
}
