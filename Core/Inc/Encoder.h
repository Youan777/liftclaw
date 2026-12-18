#ifndef ENCODER_H_
#define ENCODER_H_
#include "main.h"

#define ENC_PPR       330    /* 输出轴每圈脉冲数。必须实测，见 §10.6 */
#define ENC_WIN_MS     50    /* 测速采样窗（ms） */
#define M_Leftside 0
#define M_Rightside 1

void    Encoder_Init(void);
uint8_t    Encoder_Update(void);          /* 主循环每轮调用 */
int32_t Encoder_GetCount(uint8_t side); /* 0=左 1=右，累计脉冲 */
int16_t Encoder_GetRPM(uint8_t side);   /* 0=左 1=右，带符号 RPM */
int32_t Encoder_GetFreq(uint8_t side);

#endif /* ENCODER_H_ */
