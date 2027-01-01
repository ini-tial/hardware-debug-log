#ifndef PARSER_H
#define PARSER_H
#include<stdint.h>

typedef struct {
	float temp;
	int hum;
	float volt;
}SensorData;

typedef struct {
	int is_temp;
	int is_hum;
	int is_volt;
	int is_decimal;
	int in_number;
	float weight;
	SensorData data;
}Parser;

void parser_init(Parser* ps);
int parser_bytes(Parser* ps, uint8_t ch);

#endif
