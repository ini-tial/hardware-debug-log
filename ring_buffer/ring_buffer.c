#include"ring_buffer.h"

void rb_init(RingBuffer* rb) {
	if (rb == NULL)return;
	rb->head = 0;
	rb->tail = 0;
	for (int i = 0;i < RB_CAPACITY ;i++) {
		rb->buffer[i] = 0;
	}
	
}

int rb_is_empty(const RingBuffer* rb) {
	if (rb == NULL) {
		return 0;
	}if (rb->head == rb->tail) {
		return 1;
	}
	return 0;
}

int rb_write(RingBuffer* rb, uint8_t data) {
	if (rb == NULL) {
		return 0;
	}
	if ((rb->head + 1) % RB_CAPACITY == rb->tail) {
		return 0;
	}
	rb->buffer[rb->head] = data;
	rb->head = (rb->head + 1)%RB_CAPACITY  ;
	return 1;
}

int rb_read(RingBuffer*rb, uint8_t* data) {
	if (rb == NULL || data == NULL) {
		return 0;
	}
	if (rb->head == rb->tail) {
		return 0;
	}
	*data = rb->buffer[rb->tail];
	rb->tail = (rb->tail + 1) % RB_CAPACITY;
	return 1;
}
