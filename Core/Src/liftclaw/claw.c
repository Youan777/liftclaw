/*
 * @file   claw.c
 */

#include "claw.h"
#include "tim.h"
#include "gimbal.h"
/*============ 设置舵机角度 ===========*/
/*
 * @param ch    TIM_CHANNEL_1 |TIM_CHANNEL_2
 * @param deg   0 ~ 180 度
 */


void Set_servo( uint32_t ch, float deg)
{
	if(deg<70.0f) deg=70.0f;
	if(deg>180.0f) deg=180.0f;

	uint32_t pluse=50+(uint32_t)((deg/180.0f)*200.0f);
	__HAL_TIM_SET_COMPARE(&htim2, ch, pluse);
}

void claw_off(void)
{
	Set_servo(TIM_CHANNEL_2, 137);
}

void claw_on(void)
{
	Set_servo(TIM_CHANNEL_2, 0);
}

void servo_Init(void)
{
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
  claw_on();
  gimbal_Init();
}
