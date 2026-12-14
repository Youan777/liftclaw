#include "ps2.h"

void PS2_Init(void)
{
	PS2_DelayInit();
	PS2_EnterAnalog();

}
void PS2_DelayInit(void)     /* 上电调用一次：启动 DWT 计数器 */
{
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	DWT->CYCCNT = 0;
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void PS2_DelayUs(uint32_t us) /* 微秒延时 */
{
	uint32_t ticks = us *(SystemCoreClock / 1000000u);
	if (ticks == 0u) return;
	uint32_t start = DWT->CYCCNT;
	while ((DWT->CYCCNT - start) < ticks) { }
}
static uint8_t PS2_ReadWriteByte(uint8_t cmd)
{
	uint8_t res = 0;
	for(int i = 0;i < 8 ; i++)
		{
		uint8_t mask = (uint8_t)(1u << i);
		HAL_GPIO_WritePin(PS2_CMD_PORT, PS2_CMD_PIN, (cmd & mask) ? GPIO_PIN_SET : GPIO_PIN_RESET);
		HAL_GPIO_WritePin(PS2_CLK_PORT, PS2_CLK_PIN, GPIO_PIN_RESET);
		PS2_DelayUs(PS2_HALF_US);
		if (HAL_GPIO_ReadPin(PS2_DAT_PORT, PS2_DAT_PIN) == GPIO_PIN_SET) { res |= mask; }
		HAL_GPIO_WritePin(PS2_CLK_PORT, PS2_CLK_PIN, GPIO_PIN_SET);
		PS2_DelayUs(PS2_HALF_US);
		}

	return res;
}
void PS2_DebugOnce(void)   /* 临时：点亮测试，通过后删掉 */
{
    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_RESET);  /* CS 低 */
    uint8_t b0 = PS2_ReadWriteByte(0x01);
    uint8_t b1 = PS2_ReadWriteByte(0x42);
    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_SET);    /* CS 高 */
    printf("b0=%02X b1=%02X\r\n", b0, b1);
}

uint8_t PS2_Scan(JOYSTICK_TypeDef *js)/*调试实际数值用*/
{
	static const uint8_t cmd[9] = {0x01,0x42,0,0,0,0,0,0,0};
	uint8_t d[9];

	HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_RESET);
	for (int i = 0; i < 9; i++) d[i] = PS2_ReadWriteByte(cmd[i]);
	HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_SET);
	/* 校验：帧头 0x5A + 模拟模式（0x73 或 0x79） */
	    if (d[2] != 0x5A) return 0;
	    if (d[1] != 0x73 && d[1] != 0x79) return 0;
	js->mode    = d[1];
	js->btn1    = (uint8_t)~d[3];   /* 按下=0，取反成按下=1 */
    js->btn2    = (uint8_t)~d[4];
    js->RJoy_LR = d[5];
    js->RJoy_UD = d[6];
    js->LJoy_LR = d[7];
    js->LJoy_UD = d[8];
    return 1;
}

int16_t PS2_Axis(uint8_t raw, uint8_t center)/*摇杆实际值重映射*/
{
    int16_t d = (int16_t)raw - (int16_t)center;   /* ① 必须先转有符号！ */
    if (d > -PS2_DEADZONE && d < PS2_DEADZONE) return 0;  /* ② 死区 */
    int16_t out = d * PS2_OUT_MAX / 127;          /* ③ 映射到 ±100 */
    if (out >  PS2_OUT_MAX) out =  PS2_OUT_MAX;
    if (out < -PS2_OUT_MAX) out = -PS2_OUT_MAX;
    return out;
}

void PS2_EnterAnalog(void)/*ps2每次使用前进行一次模式配置*/
{
	 static const uint8_t c1[9] = {0x01,0x43,0x00,0x00,0x00,0,0,0,0};  /* 进配置 */
	 static const uint8_t c2[9] = {0x01,0x44,0x00,0x01,0x00,0,0,0,0};  /* 开模拟 */
	 static const uint8_t c3[9] = {0x01,0x4F,0x00,0xFF,0xFF,0,0,0,0};  /* 退配置 */
	 for (int k = 0; k < 3; k++)
	     {
	         const uint8_t *cmd = (k == 0) ? c1 : (k == 1) ? c2 : c3;
	         HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_RESET);
	         for (int i = 0; i < 9; i++) PS2_ReadWriteByte(cmd[i]);
	         HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_SET);
	         HAL_Delay(20);
	     }


}
