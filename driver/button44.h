#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "uart0_int.h"

void Keypad_Init(void);
char Keypad_GetKey(void);
