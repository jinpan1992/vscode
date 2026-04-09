#include "ring_buffer.h"

#include <stdlib.h>

int rb_init(RingBuffer *rb, size_t capacity) {
    if (rb == NULL || capacity == 0) {
        return -1;
    }

    rb->data = (uint8_t *)malloc(capacity);
    if (rb->data == NULL) {
        return -1;
    }

    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
    rb->size = 0;
    return 0;
}

void rb_free(RingBuffer *rb) {
    if (rb == NULL) {
        return;
    }

    free(rb->data);
    rb->data = NULL;
    rb->capacity = 0;
    rb->head = 0;
    rb->tail = 0;
    rb->size = 0;
}

int rb_push(RingBuffer *rb, uint8_t value) {
    if (rb == NULL || rb->data == NULL || rb_is_full(rb)) {
        return -1;
    }

    rb->data[rb->head] = value;
    rb->head = (rb->head + 1) % rb->capacity;
    rb->size++;
    return 0;
}

int rb_pop(RingBuffer *rb, uint8_t *value) {
    if (rb == NULL || rb->data == NULL || value == NULL || rb_is_empty(rb)) {
        return -1;
    }

    *value = rb->data[rb->tail];
    rb->tail = (rb->tail + 1) % rb->capacity;
    rb->size--;
    return 0;
}

size_t rb_write(RingBuffer *rb, const uint8_t *src, size_t len) {
    if (rb == NULL || rb->data == NULL || src == NULL || len == 0) {
        return 0;
    }

    size_t written = 0;
    while (written < len && !rb_is_full(rb)) {
        rb->data[rb->head] = src[written];
        rb->head = (rb->head + 1) % rb->capacity;
        rb->size++;
        written++;
    }

    return written;
}

size_t rb_read(RingBuffer *rb, uint8_t *dst, size_t len) {
    if (rb == NULL || rb->data == NULL || dst == NULL || len == 0) {
        return 0;
    }

    size_t read_count = 0;
    while (read_count < len && !rb_is_empty(rb)) {
        dst[read_count] = rb->data[rb->tail];
        rb->tail = (rb->tail + 1) % rb->capacity;
        rb->size--;
        read_count++;
    }

    return read_count;
}

int rb_is_empty(const RingBuffer *rb) {
    return (rb == NULL || rb->size == 0);
}

int rb_is_full(const RingBuffer *rb) {
    return (rb != NULL && rb->size == rb->capacity);
}

size_t rb_size(const RingBuffer *rb) {
    return rb == NULL ? 0 : rb->size;
}

size_t rb_capacity(const RingBuffer *rb) {
    return rb == NULL ? 0 : rb->capacity;
}

void rb_clear(RingBuffer *rb) {
    if (rb == NULL) {
        return;
    }

    rb->head = 0;
    rb->tail = 0;
    rb->size = 0;
}
