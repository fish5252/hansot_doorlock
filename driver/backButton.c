#include "backButton.h"

typedef struct
{
    volatile uint8_t *ddr;
    volatile uint8_t *pin;
    uint8_t btnPin;
    uint8_t prevState;
} BUTTON_cfg;
 
void buttonInit(BUTTON_cfg *button, volatile uint8_t *ddr, volatile uint8_t *pin, uint8_t pinNum)
{
    button->ddr = ddr;
    button->pin = pin;
    button->btnPin = pinNum;
    button->prevState = RELEASED;               // 아무것도 안 누른 상태로 시작
 
    *button->ddr &= ~(1 << button->btnPin);     // 버튼 핀을 입력으로 설정
}
 
uint8_t buttonGetState(BUTTON_cfg *button)
{
    uint8_t currState = *button->pin & (1 << button->btnPin);         // 버튼의 상태를 읽어옴
 
    if ((currState == PUSHED) && (button->prevState == RELEASED))     // 안 누른 상태에서 누르면
    {
        _delay_ms(50);                  // 채터링 방지를 위한 디바운스 코드
        button->prevState = PUSHED;
        return ACT_PUSH;
    }
    else if ((currState != PUSHED) && (button->prevState == PUSHED))  // 누른 상태에서 손을 떼면
    {
        _delay_ms(50);                  // 디바운스 코드
        button->prevState = RELEASED;
        return ACT_RELEASE;
    }
 
    return NO_ACT;                      // 변화 없음
}
 
// int main(void)
// {
//     BUTTON_cfg btnTog;
 
//     // 모터: 꺼진 상태(LOW)로 만든 다음 출력으로 설정
//     MOTOR_PORT &= ~(1 << MOTOR_PIN);
//     MOTOR_DDR  |=  (1 << MOTOR_PIN);
 
//     // 버튼: 입력으로 설정하고 내부 풀업 켜기 (평소 1, 누르면 0)
//     buttonInit(&btnTog, &backButton_DDR, &backButton_PIN, backButton_TOG);
//     backButton_PORT |= (1 << backButton_TOG);
//     _delay_ms(1);                       // 풀업 전압이 안정될 때까지 잠깐 대기
 
//     while (1)
//     {
//         if (buttonGetState(&btnTog) == ACT_PUSH)    // 버튼을 누르는 순간 한 번만
//         {
//             MOTOR_PORT ^= (1 << MOTOR_PIN);         // 모터 상태 반전: 꺼짐 <-> 켜짐
//         }
//     }
// }
