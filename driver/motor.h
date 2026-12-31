#define MOTOR_H
#define MOTOR_H

#include <stdint.h>

#define MOTOR_LOCK       0
#define MOTOR_UNLOCK    90

void motor_init(void);
void motor_angle(uint8_t angle);

void motor_lock(void);
void motor_unlock(void);