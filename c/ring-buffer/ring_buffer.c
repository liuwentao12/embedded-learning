#include "ring_buffer.h"

void ring_buffer_init(ring_buffer_t *rb, uint8_t *buffer, size_t capacity)
{
    rb->buffer = buffer;
    rb->capacity = capacity;
    ring_buffer_clear(rb);
}

void ring_buffer_clear(ring_buffer_t *rb)
{
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

bool ring_buffer_push(ring_buffer_t *rb, uint8_t data)
{
    if (ring_buffer_is_full(rb))
    {
        return false;
    }

    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1) % rb->capacity;
    rb->count++;

    return true;
}

bool ring_buffer_pop(ring_buffer_t *rb, uint8_t *data)
{
    if (ring_buffer_is_empty(rb))
    {
        return false;
    }

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % rb->capacity;
    rb->count--;

    return true;
}

bool ring_buffer_peek(const ring_buffer_t *rb, uint8_t *data)
{
    if (ring_buffer_is_empty(rb))
    {
        return false;
    }

    *data = rb->buffer[rb->tail];
    return true;
}

size_t ring_buffer_write(ring_buffer_t *rb,const uint8_t *data,size_t length)
{
    size_t written = 0;

    while (written < length && ring_buffer_push(rb, data[written]))
    {
        written++;
    }

    return written;
}

size_t ring_buffer_read(ring_buffer_t *rb, uint8_t *data, size_t length)
{
    size_t read = 0;

    while (read < length && ring_buffer_pop(rb, &data[read]))
    {
        read++;
    }

    return read;
}

bool ring_buffer_is_empty(const ring_buffer_t *rb)
{
    return rb->count == 0;
}

bool ring_buffer_is_full(const ring_buffer_t *rb)
{
    return rb->count == rb->capacity;
}

size_t ring_buffer_size(const ring_buffer_t *rb)
{
    return rb->count;
}

size_t ring_buffer_free_space(const ring_buffer_t *rb)
{
    return rb->capacity - rb->count;
}
