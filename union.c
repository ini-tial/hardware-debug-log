#include <stdio.h>
#include<stdint.h>
typedef  union {
	 uint32_t val;
	 uint8_t bytes[4];
}linzhao;
linzhao a;
	int main() {
	a.val = 0x12345678;
	printf("0x%08X\n", a.val);
	for (int i = 0;i <= 3;i++) {
		printf("%02X", a.bytes[i]);
	}
	printf("\n");
	return 0;
}
