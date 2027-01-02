#include "ring_buf.h"

void ring_buf_init(ring_buf_t *rb, uint8_t *storage, size_t capacity){
  rb->buf =storage;
  rb->capacity=capacity;
  rb->head=0U;
}
void ring_buf_reset(ring_buf_t *rb){
  rb->head=0U;
  rb->tail=0U;
}

uint8_t ring_buf_is_empty(const ring_buf_t *rb){
  return(rb->head==rb->tail)?1U:0U;
}

uint8_t ring_buf_is_full(const ring_buf_t *rb){
  size_t next = (rb->head + 1U) % rb->capacity;
  return (next == rb->tail) ? 1U : 0U;
}

uint8_t ring_buf_push(ring_buf_t *rb, uint8_t byte){
  size_t next = (rb->head + 1U) % rb->capacity;
  if (next == rb->tail) {
    return 0U;  /* Buffer full: drop byte */
  }
  rb->buf[rb->head] = byte;
  rb->head = next;
  return 1U;
}

uint8_t ring_buf_pop(ring_buf_t *rb, uint8_t *out){
  if (rb->head == rb->tail) {
    return 0U;  /* Buffer empty */
  }
  *out = rb->buf[rb->tail];
  rb->tail = (rb->tail + 1U) % rb->capacity;
  return 1U;
}