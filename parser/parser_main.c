#include<stdio.h>
#include"parser.h"

int main() {
	Parser ps;
	parser_init(&ps);

	char str[] = "$TEMP:25.5,HUM:60,VOLT:12.6#";
	for (int i = 0;str[i] != '\0';i++) {
		int ret = parser_bytes(&ps, (uint8_t)str[i]);
		if (ret == 1) {
			printf("done:%.1f %d %.1f\n", ps.data.temp, ps.data.hum, ps.data.volt);
		}
		else if (ret == -1) {
			printf("error at i=%d,ch=%c\n", i, str[i]);
			break;
		}
	}
	return 0;
}
