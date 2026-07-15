#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "ring_buffer.h"

int main(void)
{
    uint8_t storage[5];
    ring_buffer_t rb;
    uint8_t data = 0xA5;

    ring_buffer_init(&rb, storage, sizeof(storage));

    assert(ring_buffer_is_empty(&rb));
    assert(!ring_buffer_is_full(&rb));
    assert(ring_buffer_size(&rb) == 0);
    assert(ring_buffer_free_space(&rb) == sizeof(storage));
    assert(!ring_buffer_pop(&rb, &data));
    assert(!ring_buffer_peek(&rb, &data));
    assert(data == 0xA5);

    const uint8_t first[] = {'A', 'B', 'C'};
    assert(ring_buffer_write(&rb, first, sizeof(first)) == sizeof(first));
    assert(ring_buffer_peek(&rb, &data));
    assert(data == 'A');
    assert(ring_buffer_size(&rb) == sizeof(first));

    assert(ring_buffer_pop(&rb, &data));
    assert(data == 'A');

    const uint8_t second[] = {'D', 'E', 'F'};
    assert(ring_buffer_write(&rb, second, sizeof(second)) == sizeof(second));
    assert(ring_buffer_is_full(&rb));
    assert(ring_buffer_free_space(&rb) == 0);
    assert(rb.head == 1);
    assert(rb.tail == 1);
    assert(!ring_buffer_push(&rb, 'G'));

    const uint8_t expected[] = {'B', 'C', 'D', 'E', 'F'};
    uint8_t output[sizeof(expected)];
    assert(ring_buffer_read(&rb, output, sizeof(output)) == sizeof(output));
    assert(memcmp(output, expected, sizeof(expected)) == 0);
    assert(ring_buffer_is_empty(&rb));
    assert(rb.head == 1);
    assert(rb.tail == 1);

    const uint8_t input[] = {'1', '2', '3', '4', '5', '6', '7'};
    assert(ring_buffer_write(&rb, input, sizeof(input)) == sizeof(storage));
    assert(ring_buffer_read(&rb, output, 2) == 2);
    assert(output[0] == '1');
    assert(output[1] == '2');
    assert(ring_buffer_write(&rb, &input[5], 2) == 2);

    const uint8_t wrapped[] = {'3', '4', '5', '6', '7'};
    assert(ring_buffer_read(&rb, output, sizeof(output)) == sizeof(output));
    assert(memcmp(output, wrapped, sizeof(wrapped)) == 0);

    assert(ring_buffer_push(&rb, 'X'));
    ring_buffer_clear(&rb);
    assert(ring_buffer_is_empty(&rb));
    assert(ring_buffer_size(&rb) == 0);
    assert(ring_buffer_free_space(&rb) == sizeof(storage));
    assert(rb.head == 0);
    assert(rb.tail == 0);

    assert(ring_buffer_write(&rb, input, 0) == 0);
    assert(ring_buffer_read(&rb, output, 0) == 0);

    puts("all ring buffer tests passed");
    return 0;
}
