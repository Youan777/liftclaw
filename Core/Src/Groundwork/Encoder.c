#include "Encoder.h"

static volatile int32_t s_cnt[2];    /* 累计脉冲，ISR 里改 */
static int32_t  s_last[2];           /* 上次采样值 */
static int16_t  s_rpm[2];
static int32_t  s_freq[2];
static uint32_t s_last_tick;
static uint32_t s_last_cyc[2];     /* 上次合法边沿的周期数 */
static uint32_t s_min_cyc;         /* 最短合法间隔（周期数） */
static int32_t hist[2][3]; static uint8_t hi[2];

void Encoder_Init(void)
{
    /* 开 DWT 计数器（PS2 也用它，重复置位无害） */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL   |= DWT_CTRL_CYCCNTENA_Msk;

    /* 200us 对应多少个 CPU 周期 */
    s_min_cyc = 200U * (SystemCoreClock / 1000000U);

    s_cnt[M_Leftside]  = s_cnt[M_Rightside]  = 0;
    s_last[M_Leftside] = s_last[M_Rightside] = 0;
    s_rpm[M_Leftside]  = s_rpm[M_Rightside]  = 0;
    s_freq[M_Leftside] = s_freq[M_Rightside] = 0;
    s_last_cyc[0] = s_last_cyc[1] = 0;
    s_last_tick = HAL_GetTick();
}

uint8_t Encoder_Update(void)
{
	   uint32_t now = HAL_GetTick();
	   uint32_t dt  = now - s_last_tick;
	   uint8_t  i;

	   if (dt < ENC_WIN_MS) return 0;            /* 没到窗口，先不更新 */

	   for (i = 0; i < 2; i++)
	       {
		   int32_t cur = s_cnt[i];
		   int32_t d   = cur - s_last[i];
		   int32_t rpm = d * 60000 / ((int32_t)ENC_PPR * (int32_t)dt);

		   hist[i][hi[i]] = rpm; hi[i] = (hi[i]+1)%3;
		   int32_t a=hist[i][0],b=hist[i][1],c=hist[i][2];
		   int32_t med = (a>b)?((b>c)?b:((a>c)?c:a)):((a>c)?a:((b>c)?c:b));
		   s_freq[i] = med;   /* 用中值，单窗口毛刺被滤掉 */

		   s_freq[i] = d * 1000 / (int32_t)dt;
		   if (s_freq[i] > -20 && s_freq[i] < 20) s_freq[i] = 0;   /* 静止死区 */
		   s_rpm[i]  = (int16_t)(rpm);
		   s_last[i] = cur;
	       }
	   s_last_tick = now;
	   return 1;
}


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    uint32_t t = DWT->CYCCNT;

    if (GPIO_Pin == GPIO_PIN_8)
    {
        if ((t - s_last_cyc[M_Rightside]) < s_min_cyc) return;   /* 太密 → 噪声，丢 */
        s_last_cyc[M_Rightside] = t;

        if (GPIOB->IDR & ENC_LB_Pin) s_cnt[M_Rightside]++;
        else                         s_cnt[M_Rightside]--;
    }
    else if (GPIO_Pin == GPIO_PIN_14)
    {
        if ((t - s_last_cyc[M_Leftside]) < s_min_cyc) return;
        s_last_cyc[M_Leftside] = t;

        if (GPIOB->IDR & ENC_RB_Pin) s_cnt[M_Leftside]--;
        else                         s_cnt[M_Leftside]++;
    }
}

int32_t Encoder_GetCount(uint8_t side) { return s_cnt[side]; }
int16_t Encoder_GetRPM(uint8_t side)   { return s_rpm[side]; }
int32_t Encoder_GetFreq(uint8_t side) { return s_freq[side]; }




