#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct
{
    uint8_t *buffer;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} ring_buffer_t;

void ring_buffer_init(ring_buffer_t *rb, uint8_t *buffer, size_t capacity);
void ring_buffer_clear(ring_buffer_t *rb);

bool ring_buffer_push(ring_buffer_t *rb, uint8_t data);
bool ring_buffer_pop(ring_buffer_t *rb, uint8_t *data);
bool ring_buffer_peek(const ring_buffer_t *rb, uint8_t *data);

/* Return the number of bytes actually written or read. */
size_t ring_buffer_write(ring_buffer_t *rb,const uint8_t *data,size_t length);
size_t ring_buffer_read(ring_buffer_t *rb, uint8_t *data, size_t length);

bool ring_buffer_is_empty(const ring_buffer_t *rb);
bool ring_buffer_is_full(const ring_buffer_t *rb);
size_t ring_buffer_size(const ring_buffer_t *rb);
size_t ring_buffer_free_space(const ring_buffer_t *rb);

#endif /* RING_BUFFER_H */
