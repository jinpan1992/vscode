#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 10

typedef struct {
    int buffer[BUFFER_SIZE]; // 缓存数组
    int head;                // 头指针
    int tail;                // 尾指针
    int count;               // 缓存中的元素数量
} CircularBuffer;

// 初始化循环缓存
void initCircularBuffer(CircularBuffer* cb) {
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}

// 判断缓存是否为空
int isCircularBufferEmpty(const CircularBuffer* cb) {
    return cb->count == 0;
}

// 判断缓存是否已满
int isCircularBufferFull(const CircularBuffer* cb) {
    return cb->count == BUFFER_SIZE;
}

// 向缓存中添加元素
int enqueueCircularBuffer(CircularBuffer* cb, int value) {
    if (isCircularBufferFull(cb)) {
        return 0; // 缓存已满，无法添加
    }
    cb->buffer[cb->tail] = value;
    cb->tail = (cb->tail + 1) % BUFFER_SIZE;
    cb->count++;
    return 1;
}

// 从缓存中取出元素
int dequeueCircularBuffer(CircularBuffer* cb, int* value) {
    if (isCircularBufferEmpty(cb)) {
        return 0; // 缓存为空，无法取出
    }
    *value = cb->buffer[cb->head];
    cb->head = (cb->head + 1) % BUFFER_SIZE;
    cb->count--;
    return 1;
}

// 测试循环缓存
int main() {
    CircularBuffer cb;
    initCircularBuffer(&cb);

    // 向缓存中添加元素
    printf("Enqueuing elements:\n");
    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (!enqueueCircularBuffer(&cb, i)) {
            printf("Failed to enqueue %d\n", i);
        } else {
            printf("Enqueued: %d\n", i);
        }
    }

    // 尝试添加超出缓存大小的元素
    if (!enqueueCircularBuffer(&cb, BUFFER_SIZE)) {
        printf("Buffer is full, cannot enqueue more elements\n");
    }

    // 从缓存中取出元素
    printf("\nDequeuing elements:\n");
    int value;
    while (dequeueCircularBuffer(&cb, &value)) {
        printf("Dequeued: %d\n", value);
    }

    // 尝试从空缓存中取出元素
    if (!dequeueCircularBuffer(&cb, &value)) {
        printf("Buffer is empty, cannot dequeue more elements\n");
    }

    return 0;
}
