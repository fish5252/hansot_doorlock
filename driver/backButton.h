#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

//#include "motor.h"

#define backButton_PORT PORTA   // 버튼이 연결된 포트    
#define backButton_DDR  DDRA    // 버튼이 연결된 포트 A의 방향 설정 레지스터
#define backButton_PIN  PINA    // 버튼이 연결된 포트 A의 입력 상태 읽기 레지스터
#define backButton_TOG   0      // 버튼을 PA0 에 연결 (반대쪽은 GND)

#define MOTOR_DDR    DDRC
#define MOTOR_PORT   PORTC
#define MOTOR_PIN    0      // 모터 드라이버 입력을 PC0 에 연결

enum {PUSHED, RELEASED};
enum {NO_ACT, ACT_PUSH, ACT_RELEASE};

void buttonInit(BUTTON_cfg *button, volatile uint8_t *ddr, volatile uint8_t *pin, uint8_t pinNum);
uint8_t buttonGetState(BUTTON_cfg *button);