#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "uart0_int.h"

#define F_CPU 16000000UL

void Keypad_Init(void);
char Keypad_GetKey(void);
