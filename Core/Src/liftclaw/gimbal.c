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
 * @param cmd  正负为旋转方向，大小为旋转速度
 *
 */

#define gimbal_speed_deg  90.0f   // 单位°/s
#define gimbal_dt_max     50U     //最大积分量

static float gimbal_deg=90.0f;     //开始放在正车头
static uint32_t gimbal_last_tick = 0;

void gimbal_turn(int8_t gimbal_cmd)
{
	uint32_t gimbal_now = HAL_GetTick();
	uint32_t dt_ms = gimbal_now - gimbal_last_tick;
	gimbal_last_tick = gimbal_now;

	if(dt_ms==0U) dt_ms=1U;
    if(dt_ms > gimbal_dt_max) dt_ms=gimbal_dt_max;

    if(gimbal_cmd==0) return;
    if (gimbal_cmd> 100)  gimbal_cmd = 100;
    if (gimbal_cmd < -100) gimbal_cmd= -100;

    float speed = gimbal_speed_deg * ((float)gimbal_cmd / 100.0f);
	gimbal_deg += speed* ((float)dt_ms/1000.0f);
	if(gimbal_deg > 180.0f) gimbal_deg = 180.0f;        //防止超出转动范围
	if(gimbal_deg < 0.0f) gimbal_deg = 0.0f;

	Set_servo(TIM_CHANNEL_1, gimbal_deg);
}


void gimbal_Init(void)
{
	gimbal_last_tick = HAL_GetTick();
	Set_servo(TIM_CHANNEL_1, gimbal_deg);
}
