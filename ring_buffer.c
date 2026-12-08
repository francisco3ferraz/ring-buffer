#include "ring_buffer.h"
#include <stdbool.h>

RingBuffer rb_init(void) {
  RingBuffer rb;
  rb.head = rb.tail = rb.count = 0;
  return rb;
}

bool rb_put(RingBuffer *rb, uint8_t byte) {
  if (rb_is_full(rb))
    return false;

  rb->buf[rb->head] = byte;
  rb->head = (rb->head + 1) & (RING_BUFFER_SIZE - 1);
  rb->count++;

  return true;
}

bool rb_get(RingBuffer *rb, uint8_t *byte) {
  if (rb_is_empty(rb))
    return false;

  *byte = rb->buf[rb->tail];
  rb->tail = (rb->tail + 1) & (RING_BUFFER_SIZE - 1);
  rb->count--;

  return true;
}

bool rb_is_empty(const RingBuffer *rb) { return rb->count == 0; }

bool rb_is_full(const RingBuffer *rb) { return rb->count == RING_BUFFER_SIZE; }

size_t rb_count(const RingBuffer *rb) { return rb->count; }
