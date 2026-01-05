#include <string>

#include "conv.h"


int to_int(int* res_ptr, char* str, int str_len) {
	int status = 0;
	int res = 0;
	int sign = 0;

	int i = 0;
	while (i < str_len) {
		if (str[i] == '\0') break;

		if (isdigit(str[i])) {
			res = res * 10 + (str[i] - '0');
		}
		else if (str[i] == '+') {
			sign = 1;
		}
		else if (str[i] == '-') {
			sign = -1;
		}
		else {
			status = 1;
		}
		i++;
	}

	if (sign != 0) res = sign * res;
	*res_ptr = res;
	return status;
}


int to_long(long* res_ptr, char* str, int str_len) {
	int status = 0;
	long res = 0;
	int sign = 0;

	int i = 0;
	while (i < str_len) {
		if (str[i] == '\0') break;

		if (isdigit(str[i])) {
			res = res * 10 + (str[i] - '0');
		}
		else if (str[i] == '+') {
			sign = 1;
		}
		else if (str[i] == '-') {
			sign = -1;
		}
		else {
			status = 1;
		}
		i++;
	}

	if (sign != 0) res = sign * res;
	*res_ptr = res;
	return status;
}


int to_double(double* res_ptr, char* str, int str_len) {
	int status = 0;
	int res = 0;
	int sign = 0;
	bool is_dec = false;
	double dec_mul = 0.1;

	int i = 0;
	while (i < str_len) {
		if (str[i] == '\0') break;

		if (isdigit(str[i])) {
			if (is_dec) {
				res = res + dec_mul * (str[i] - '0');
			}
			else {
				res = res * 10 + (str[i] - '0');
			}
		}
		else if (str[i] == '.') {
			is_dec = true;
		}
		else if (str[i] == '+') {
			sign = 1;
		}
		else if (str[i] == '-') {
			sign = -1;
		}
		else {
			status = 1;
		}
		i++;
	}

	if (sign != 0) res = static_cast<double>(sign) * res;
	*res_ptr = res;
	return status;
}
