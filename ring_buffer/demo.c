#include "ring_buffer.h"

#include <stdio.h>

int main(void) {
    RingBuffer rb;
    if (rb_init(&rb, 8) != 0) {
        printf("ring buffer init failed\n");
        return 1;
    }

    const uint8_t in[] = {1, 2, 3, 4, 5};
    size_t written = rb_write(&rb, in, sizeof(in));
    printf("written=%zu, size=%zu\n", written, rb_size(&rb));

    uint8_t out[8] = {0};
    size_t readn = rb_read(&rb, out, sizeof(out));
    printf("read=%zu, data:", readn);
    for (size_t i = 0; i < readn; ++i) {
        printf(" %u", out[i]);
    }
    printf("\n");

    rb_free(&rb);
    return 0;
}
