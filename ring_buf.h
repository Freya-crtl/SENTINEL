#ifndef RING_BUF_H
#define RING_BUF_H

#include <stdint.h>
#include <stddef.h>

typedef struct{
  uint8_t *buf;
  size_t capacity;
  size_t head;
  size_t tail;
} ring_buf_t;

void ring_buf_init(ring_buf_t *rb, uint8_t *storage, size_t capacity);
void ring_buf_reset(ring_buf_t *rb);
uint8_t ring_buf_is_empty(const ring_buf_t *rb);
uint8_t ring_buf_is_full(const ring_buf_t *rb);
uint8_t ring_buf_push(ring_buf_t *rb, uint8_t byte);
uint8_t ring_buf_pop(ring_buf_t *rb, uint8_t *out);

#endif