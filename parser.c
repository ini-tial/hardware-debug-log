#include"parser.h"

void parser_init(Parser* ps) {
	if (ps == NULL)
		return ;

	ps->is_temp = 0;
	ps->is_hum = 0;
	ps->is_volt = 0;
	ps->is_decimal = 0;
	ps->in_number = 0;
	ps->weight = 0.1f;

	ps->data.temp= 0;
	ps->data.hum= 0;
	ps->data.volt= 0;
}

int parser_bytes(Parser* ps, uint8_t ch) {
	if (ps == NULL) {
		return -1;
	}
	if (ch == '#') {
		return 1;
	}
	if (ps->in_number == 0) {
		if (ch == ':') {
			ps->in_number = 1;
			if (ps->is_temp == 0 && ps->is_hum == 0 && ps->is_volt == 0) {
				ps->is_temp = 1;
			}
		}
		return 0;
	}
	if (ch == ',') {
		if (ps->is_temp == 1) {
			ps->is_temp = 0;
			ps->is_hum = 1;
		}
		else if (ps->is_hum == 1) {
			ps->is_hum = 0;
			ps->is_volt = 1;
		}
		ps->in_number = 0;
		ps->is_decimal = 0;
		ps->weight = 0.1f;
		return 0;
	}
	if (ch == '.') {
		if (ps->is_decimal == 1) {
			return -1;
		}
		ps->is_decimal = 1;
		ps->weight = 0.1f;
		return 0;
	}

	if (ch >= '0' && ch <= '9') {
		if (ps->is_temp == 1) {
			if (ps->is_decimal == 0) {
				ps->data.temp = ps->data.temp * 10 + (ch - '0');
			}
			else {
				ps->data.temp += (ch - '0') * ps->weight;
				ps->weight *= 0.1f;
			}
		}
		else if (ps->is_hum == 1) {
			ps->data.hum = ps->data.hum * 10 + (ch - '0');
		}
		else if (ps->is_volt == 1) {
			if (ps->is_decimal == 0) {
				ps->data.volt = ps->data.volt * 10 + (ch - '0');
			}
			else {
				ps->data.volt += (ch - '0') * ps->weight;
				ps->weight *= 0.1f;
			}
		}
		return 0;
	}
	return -1;
}
