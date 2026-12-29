#include <stdio.h>  // printf 输出两次取出的最小值

// 调用前保证堆底还有空间。
void push(int heap[], int *size, int x) {
    int i = *size;
    (*size)++;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[parent] <= x) {
            break;
        }
        heap[i] = heap[parent];
        i = parent;
    }
    heap[i] = x;
}

// 从非空堆取走根，再给原来的末项找位置。
int pop_min(int heap[], int *size) {
    int result = heap[0];
    (*size)--;
    int last = heap[*size];
    int i = 0;
    while (2 * i + 1 < *size) {
        int child = 2 * i + 1;
        if (child + 1 < *size && heap[child + 1] < heap[child]) {
            child++;
        }
        if (last <= heap[child]) {
            break;
        }
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
    return result;
}

int main(void) {
    int input[] = {5, 2, 7, 1};
    int heap[sizeof input / sizeof input[0]];
    int size = 0;
    for (size_t i = 0; i < sizeof input / sizeof input[0]; i++) {
        push(heap, &size, input[i]);
    }
    if (size < 2) {
        return 1;
    }
    int first = pop_min(heap, &size);
    int second = pop_min(heap, &size);
    printf("%d %d\n", first, second);
    return 0;
}
