#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t *data;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t size;
} RingBuffer;

int rb_init(RingBuffer *rb, size_t capacity);
void rb_free(RingBuffer *rb);

int rb_push(RingBuffer *rb, uint8_t value);
int rb_pop(RingBuffer *rb, uint8_t *value);

size_t rb_write(RingBuffer *rb, const uint8_t *src, size_t len);
size_t rb_read(RingBuffer *rb, uint8_t *dst, size_t len);

int rb_is_empty(const RingBuffer *rb);
int rb_is_full(const RingBuffer *rb);
size_t rb_size(const RingBuffer *rb);
size_t rb_capacity(const RingBuffer *rb);
void rb_clear(RingBuffer *rb);

#ifdef __cplusplus
}
#endif

#endif /* RING_BUFFER_H */
