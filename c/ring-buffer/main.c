#include <stdio.h>

#include "ring_buffer.h"

int main(void)
{
    uint8_t storage[5];
    ring_buffer_t rb;
    uint8_t data;

    ring_buffer_init(&rb, storage, sizeof(storage));

    const uint8_t first[] = {'A', 'B', 'C'};
    size_t written = ring_buffer_write(&rb, first, sizeof(first));
    printf("write A B C: %zu bytes\n", written);

    if (ring_buffer_pop(&rb, &data))
    {
        printf("single pop: %c\n", (char)data);
    }

    const uint8_t second[] = {'D', 'E', 'F'};
    written = ring_buffer_write(&rb, second, sizeof(second));
    printf("write D E F: %zu bytes\n", written);
    printf("after wrap: head=%zu tail=%zu count=%zu\n",rb.head,rb.tail,rb.count);

    if (!ring_buffer_push(&rb, 'G'))
    {
        puts("push G rejected: buffer is full");
    }

    uint8_t output[5];
    size_t read = ring_buffer_read(&rb, output, sizeof(output));

    printf("batch read:");
    for (size_t i = 0; i < read; ++i)
    {
        printf(" %c", (char)output[i]);
    }
    putchar('\n');

    return 0;
}
