#ifndef RING_BUFFER_H
#define RING_BUFFER_H
#include <stdint.h>
#define RB_CAPACITY 64

typedef struct {
	uint8_t buffer[RB_CAPACITY ];
	int head;
	int tail;
}RingBuffer;

void rb_init(RingBuffer* rb);
int rb_write(RingBuffer* rb, uint8_t data);
int rb_read(RingBuffer* rb, uint8_t *data);
int rb_is_empty(const RingBuffer* rb);
#endif
