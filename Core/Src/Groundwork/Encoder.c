#include "Encoder.h"

static volatile int32_t s_cnt[2];    /* 累计脉冲，ISR 里改 */
static int32_t  s_last[2];           /* 上次采样值 */
static int16_t  s_rpm[2];
static uint32_t s_last_tick;

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    switch (GPIO_Pin)
    {
    case GPIO_PIN_8:                        /* 左 A 上升沿 */
        /*   读 B 相（PB9）判方向
         *   B 为高 -> 正转，计数 +1
         *   B 为低 -> 反转，计数 -1
         *   读反了就把 +1/-1 对调（或者改接线）
         */
		 if (HAL_GPIO_ReadPin(ENC_LB_GPIO_Port, ENC_LB_Pin) == GPIO_PIN_SET)
				s_cnt[0]++;                                 /* B 高 -> 正转 */
			else
				s_cnt[0]--;                                 /* B 低 -> 反转 */
         break;

    case GPIO_PIN_14:                       /* 右 A 上升沿 */
    	 if (HAL_GPIO_ReadPin(ENC_RB_GPIO_Port, ENC_RB_Pin) == GPIO_PIN_SET)
				s_cnt[1]++;
			else
				s_cnt[1]--;
		 break;


    default:
        break;
    }
}

void Encoder_Init(void)
{
    s_cnt[0] = s_cnt[1] = 0;
    s_last[0] = s_last[1] = 0;
    s_rpm[0] = s_rpm[1] = 0;
    s_last_tick = HAL_GetTick();
}

void Encode_Update(void)
{
	   uint32_t now = HAL_GetTick();
	   uint32_t dt  = now - s_last_tick;
	   uint8_t  i;

	   if (dt < ENC_WIN_MS) return;            /* 没到窗口，先不更新 */

	   for (i = 0; i < 2; i++)
	       {
	           int32_t cur = s_cnt[i];
	           int32_t d   = cur - s_last[i];
	           int32_t rpm = d * 60000 / (ENC_PPR * dt);
	           s_rpm[i]  = (int16_t)(rpm);           /* 你写 */
	           s_last[i] = cur;
	       }
	   s_last_tick = now;
}

int32_t Encoder_GetCount(uint8_t side) { return s_cnt[side]; }
int16_t Encoder_GetRPM(uint8_t side)   { return s_rpm[side]; }





