# ring-buffer
A fixed-size circular byte buffer in C, with no dynamic allocation.

Include `ring_buffer.h` and compile `ring_buffer.c`. The storage lives inside the `RingBuffer` struct, so a buffer is just a variable: `RingBuffer rb = rb_init();`.

| Function | Effect |
|---|---|
| `rb_init()` | returns an empty buffer |
| `rb_put(rb, byte)` | appends `byte`; returns `false` if the buffer is full |
| `rb_get(rb, &byte)` | removes the oldest byte into `byte`; returns `false` if the buffer is empty |
| `rb_is_empty(rb)` | `true` when no bytes are stored |
| `rb_is_full(rb)` | `true` when `RING_BUFFER_SIZE` bytes are stored |
| `rb_count(rb)` | number of bytes stored |

## Capacity must be a power of two

The capacity is `RING_BUFFER_SIZE` (16) in `ring_buffer.h`. Indexes wrap with a mask (`& (RING_BUFFER_SIZE - 1)`) instead of `%`, which only works for powers of two, so any other value fails the build with a static assertion.

## A full buffer rejects new bytes

`rb_put` on a full buffer returns `false` and **does not** overwrite the oldest byte. Full and empty are told apart by a `count` field, so all `RING_BUFFER_SIZE` slots are usable.

## Tests

```
make test
```
