#include <assert.h>
#include <stdio.h>

#include "ring_buffer.h"

static void test_new_buffer_is_empty(void) {
  RingBuffer rb = rb_init();
  uint8_t byte;

  assert(rb_is_empty(&rb));
  assert(!rb_is_full(&rb));
  assert(rb_count(&rb) == 0);
  assert(!rb_get(&rb, &byte));
}

static void test_put_then_get_returns_same_byte(void) {
  RingBuffer rb = rb_init();
  uint8_t byte;

  assert(rb_put(&rb, 42));
  assert(rb_count(&rb) == 1);
  assert(!rb_is_empty(&rb));

  assert(rb_get(&rb, &byte));
  assert(byte == 42);
  assert(rb_is_empty(&rb));
}

static void test_bytes_come_out_in_order(void) {
  RingBuffer rb = rb_init();
  uint8_t byte;

  assert(rb_put(&rb, 1));
  assert(rb_put(&rb, 2));
  assert(rb_put(&rb, 3));

  assert(rb_get(&rb, &byte) && byte == 1);
  assert(rb_get(&rb, &byte) && byte == 2);
  assert(rb_get(&rb, &byte) && byte == 3);
}

static void test_full_buffer_rejects_put(void) {
  RingBuffer rb = rb_init();
  uint8_t byte;

  for (int i = 0; i < RING_BUFFER_SIZE; i++)
    assert(rb_put(&rb, (uint8_t)i));

  assert(rb_is_full(&rb));
  assert(rb_count(&rb) == RING_BUFFER_SIZE);
  assert(!rb_put(&rb, 99));

  // The rejected byte must not have overwritten anything.
  for (int i = 0; i < RING_BUFFER_SIZE; i++)
    assert(rb_get(&rb, &byte) && byte == i);
  assert(rb_is_empty(&rb));
}

static void test_wrap_around(void) {
  RingBuffer rb = rb_init();
  uint8_t byte;

  for (int i = 0; i < RING_BUFFER_SIZE; i++)
    assert(rb_put(&rb, (uint8_t)i));
  assert(rb_get(&rb, &byte) && byte == 0);

  // The write position is at the end of the array, so this put must wrap.
  assert(rb_put(&rb, 99));
  assert(rb_is_full(&rb));

  for (int i = 1; i < RING_BUFFER_SIZE; i++)
    assert(rb_get(&rb, &byte) && byte == i);
  assert(rb_get(&rb, &byte) && byte == 99);
  assert(rb_is_empty(&rb));
}

static void test_fill_drain_fill(void) {
  RingBuffer rb = rb_init();
  uint8_t byte;

  for (int round = 0; round < 3; round++) {
    uint8_t base = (uint8_t)(round * 100);

    for (int i = 0; i < RING_BUFFER_SIZE; i++)
      assert(rb_put(&rb, (uint8_t)(base + i)));
    assert(rb_is_full(&rb));

    for (int i = 0; i < RING_BUFFER_SIZE; i++)
      assert(rb_get(&rb, &byte) && byte == (uint8_t)(base + i));
    assert(rb_is_empty(&rb));
    assert(!rb_get(&rb, &byte));
  }
}

int main(void) {
  test_new_buffer_is_empty();
  test_put_then_get_returns_same_byte();
  test_bytes_come_out_in_order();
  test_full_buffer_rejects_put();
  test_wrap_around();
  test_fill_drain_fill();
  puts("all tests passed");
  return 0;
}
