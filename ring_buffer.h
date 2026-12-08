#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define RING_BUFFER_SIZE 16

_Static_assert(RING_BUFFER_SIZE > 0 &&
                   (RING_BUFFER_SIZE & (RING_BUFFER_SIZE - 1)) == 0,
               "RING_BUFFER_SIZE must be a power of two");

typedef struct {
  uint8_t buf[RING_BUFFER_SIZE];
  size_t head;
  size_t tail;
  size_t count;
} RingBuffer;

RingBuffer rb_init(void);
bool rb_put(RingBuffer *rb, uint8_t byte);
bool rb_get(RingBuffer *rb, uint8_t *byte);
bool rb_is_empty(const RingBuffer *rb);
bool rb_is_full(const RingBuffer *rb);
size_t rb_count(const RingBuffer *rb);

#endif
