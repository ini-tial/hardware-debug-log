#include<stdio.h>
#include"ring_buffer.h"

int main(void) {
	/*RingBuffer rb;
	rb_init(&rb);
	printf("init empty:%d\n",rb_is_empty (&rb));

	printf("write A:%d\n",rb_write(&rb,'A'));
	printf("write B:%d\n",rb_write(&rb,'B'));

	printf("after write empty:%d\n",rb_is_empty (&rb) );
	printf("head=%d tail=%d\n",rb.head,rb.tail );
	printf("buf[0]=%c buf[1]=%c\n",rb.buffer[0],rb.buffer[1]);

	printf("write NULL:%d\n",rb_write(NULL,'C'));
	printf("empty NULL:%d\n", rb_is_empty(NULL));

	uint8_t out = 0;

	int r1 = rb_read(&rb, &out);
	printf("read1:%d,out=%c,head=%d,tail=%d\n", r1, out, rb.head, rb.tail);
	int r2 = rb_read(&rb, &out);
	printf("read2:%d,out=%c,head=%d,tail=%d\n", r2, out, rb.head, rb.tail);
	int r3 = rb_read(&rb, &out);
	printf("read3:%d,out=%c,head=%d,tail=%d\n", r3, out, rb.head, rb.tail);
	printf("read NULL rb:%d\n", rb_read(NULL, &out));
	printf("read NULL data:%d\n", rb_read(&rb,NULL));*/

	RingBuffer rb;
	rb_init(&rb);
	int success_count = 0;
	for (int i = 0;i < RB_CAPACITY - 1;i++) {
		if (rb_write(&rb, (uint8_t)i) == 1) {
			success_count++;
		}
	}
	printf("success_count=%d\n", success_count);
	printf("after fill:head=%d\n tail=%d\n", rb.head, rb.tail);

	int r64 = rb_write(&rb, 0xFF);
	printf("write 64th:%d\n", r64);

	uint8_t out = 0xEE;
	int rd1 = rb_read(&rb, &out);
	printf("read1:%d,out=%u,head=%d,tail=%d\n", rd1, out, rb.head, rb.tail);

	int wr_again = rb_write(&rb, 0xAA);
	printf("write again:%d,head=%d,tail:%d\n", wr_again, rb.head, rb.tail);

	int rd2 = rb_read(&rb, &out);
	printf("read2:%d,out=%u,head=%d,tail=%d\n", rd2, out, rb.head, rb.tail);

	return 0;
}
