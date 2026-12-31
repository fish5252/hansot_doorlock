#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define backButton_PORT PORTG   // 버튼이 연결된 포트    
#define backButton_DDR  DDRG    // 버튼이 연결된 포트 G의 방향 설정 레지스터
#define backButton_PIN  PING    // 버튼이 연결된 포트 G의 입력 상태 읽기 레지스터
#define backButton_Num   0      // 버튼을 PG0 에 연결

enum {PUSHED, RELEASED};
enum {NO_ACT, ACT_PUSH, ACT_RELEASE};

typedef struct
{
    volatile uint8_t *ddr;
    volatile uint8_t *pin;
    uint8_t btnPin;
    uint8_t prevState;
} BUTTON_cfg;

void backbuttonInit(BUTTON_cfg *button, volatile uint8_t *ddr, volatile uint8_t *pin, uint8_t pinNum);
uint8_t backbuttonGetState(BUTTON_cfg *button);