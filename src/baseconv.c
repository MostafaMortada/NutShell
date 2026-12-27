/**
 * --------------------------------------
 *
 * Hexes Source Code - baseconv.c
 * By StephenM
 * Copyright 2024 - 2026
 * License: GPL-3.0
 *
 * --------------------------------------
**/

#include "baseconv.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
//#include "globals.h"

#define digits_in_uppercase 1 // This file is from Hexes, and it had this option in config, Ima just #define it here

char *uint_to_base(unsigned int num, int base, int digitcount) {
	char digits[73] =
		"0123456789abcdefghijklmnopqrstuvwxyz"
		"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char *buffer = malloc(digitcount + 1); // Thank you TIny_Hacker for showing me the magic of dynamic memory allocation
	unsigned int a = num;
	unsigned int r = 0;
	for (int i = digitcount - 1; i >= 0; i--) {
		r = a % base;
		a = a / base;
		buffer[i] = digits[r + 36 * (digits_in_uppercase ? 1 : 0)];
	}
	buffer[digitcount] = '\0';
	return buffer;
}

unsigned int base_to_uint(char *str, int base) {
	int len = strlen(str);
	int n = 0;
	for (int i = 0; i < len; i++) {
		unsigned char c = str[i];
		n = n * base + ((c >= '0' && c <= '9') ? c - '0' : c + 10 - (c >= 'a' && c <= 'a' - 10 + base ? 'a' : c >= 'A' && c <= 'a' - 10 + base ? 'A' : 10 + c));
	}
	return n;
}
