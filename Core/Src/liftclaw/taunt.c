/*
 * taunt.c
 */
#include "main.h"
#include "claw.h"
#include "Motor.h"
#include "gimbal.h"
#include "steppedmotor.h"
#include "ps2.h"
#include "OLED.h"
#include "app.h"
#include "Encoder.h"

uint32_t taunt_last_tick = 0;
static uint8_t claw_toggle = 0;

void taunt_start(void)                  //重置节拍
{
	claw_toggle = 1;
	claw_on();
	taunt_last_tick = HAL_GetTick();
}


void taunt(void)
{

	if(HAL_GetTick() - taunt_last_tick >= 500U)
	{
		taunt_last_tick = HAL_GetTick();
		claw_toggle = !claw_toggle;
		if(claw_toggle)
		{
			claw_on();
		}else
		{
			claw_off();
		}
	}

}
