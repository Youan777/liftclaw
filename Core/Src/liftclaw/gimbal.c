/*
 * gimbal.c
 *
 *
 */

#include "main.h"
#include "claw.h"
#include "gimbal.h"

/*=========== 云台转动 ===========*/
/*
 * @brief 按住一直转，松手停
 * @param dir  为+1顺时针转，-1逆时针转
 *
 */

#define gimbal_ms	20           //轮询 20ms 一轮
#define gimbal_v    60.0f           //角速度 60 rad/s

static float gimbal_deg=90.0f;     //开始放在正车头

void gimbal_turn(int8_t dir)
{
	if(dir==0) return;

	float step = gimbal_v * (gimbal_ms/1000.0f);       //一步1.2°

	gimbal_deg += (float)dir*step;
	if(gimbal_deg > 180.0f) gimbal_deg = 180.0f;        //防止超出转动范围
	if(gimbal_deg < 0.0f) gimbal_deg = 0.0f;

	Set_servo(TIM_CHANNEL_1, gimbal_deg);
}


void gimbal_Init(void)
{
	Set_servo(TIM_CHANNEL_1, gimbal_deg);
}
