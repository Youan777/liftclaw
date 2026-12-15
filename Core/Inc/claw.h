/*
 * claw.h
 *
 *
 */

#ifndef INC_CLAW_H_
#define INC_CLAW_H_

#include "main.h"
/*============ 设置舵机角度 ===========*/
/*
 * @param ch    TIM_CHANNEL_1 |TIM_CHANNEL_2
 * @param deg   0 ~ 180 度
 */

void Set_servo(uint32_t ch, float deg);

void claw_off(void);     //爪子关
void claw_on(void);      //爪子开

void servo_Init(void);

#endif /* INC_CLAW_H_ */
