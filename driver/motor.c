#include <stdint.h>
#include <avr/io.h>
#include "motor.h"

void motor_init(void)
{
    // OC1A(PB5) 출력 설정
    DDRB |= (1 << PB5);

    // Timer1 초기화
    TCCR1A = (1 << COM1A1) | (1 << WGM11);

    TCCR1B = (1 << WGM13) |
             (1 << WGM12) |
             (1 << CS11)  |
             (1 << CS10);

    // 20ms 주기
    ICR1 = 4999;

    // 초기 위치
    OCR1A = 375;
}

void motor_angle(uint8_t angle)
{
    if (angle > 180)
        angle = 180;

    OCR1A = 250 + ((uint32_t)angle * 250 / 180);
}

void motor_lock(void)
{
    motor_angle(MOTOR_LOCK);
}

void motor_unlock(void)
{
    motor_angle(MOTOR_UNLOCK);
}
