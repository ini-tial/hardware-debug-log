#include<stdio.h>
#include"parser.h"
#include"ring_buffer.h"
#include<stdint.h>

int main(void) {
	Parser ps;
	RingBuffer rb;
	rb_init(&rb);
	parser_init(&ps);

	char str[] = "$TEMP:25.5,HUM:60,VOLT:12.6#";
	for (int i = 0;str[i] != '\0';i++) {
		if (rb_write(&rb, (uint8_t)str[i]) != 1) {
			printf("rb_write failed at%d\n",i);
			return 1;
		}
	}

	uint8_t ch = 0;
	while (rb_read(&rb, &ch) == 1) {
		int ret = parser_bytes(&ps, ch);
		if (ret == 1) {
			printf("done:%.1f %d %.1f", ps.data.temp, ps.data.hum, ps.data.volt);
			break;
		}
		else if(ret==-1){
			printf("parser error at ch=%c\n", ch);
			break;
		}
	}
	return 0;
}
