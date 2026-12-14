#ifndef PS2_H
#define PS2_H

/* ==== 标定参数（VOFA 观察后修改）==== */
#define PS2_CENTER_LX   127   /* 左摇杆X中位：松手实测平均值 */
#define PS2_CENTER_LY   128   /* 左摇杆Y中位 */
#define PS2_CENTER_RX   127   /* 右摇杆X中位 */
#define PS2_CENTER_RY   128   /* 右摇杆Y中位 */
#define PS2_DEADZONE    8     /* 死区：|raw-中位|<8 视为0，消除松手漂移 */
#define PS2_OUT_MAX     100   /* 输出满量程 ±100 */
#define PS2_LOST_LIMIT  3     /* 连续无效帧>=3 判失联 */


#include "main.h"
#include <stdio.h>

/* ==== PS2 接收器引脚==== */
#define PS2_CS_PORT   GPIOA
#define PS2_CS_PIN    GPIO_PIN_4   /* 片选：通信期间拉低 */
#define PS2_CLK_PORT  GPIOA
#define PS2_CLK_PIN    GPIO_PIN_5   /* 时钟：单片机产生 */
#define PS2_DAT_PORT  GPIOA
#define PS2_DAT_PIN   GPIO_PIN_6   /* 数据：接收器 -> 单片机 */
#define PS2_CMD_PORT  GPIOA
#define PS2_CMD_PIN   GPIO_PIN_7   /* 命令：单片机 -> 接收器 */

/* ==== 时序参数（通信不稳时先调这里）==== */
#define PS2_HALF_US   16   /* 半个时钟的等待微秒数，参考工程用 16 */
void PS2_DelayInit(void);        /* 上电调用一次：启动 DWT 计数器 */
void PS2_DelayUs(uint32_t us);   /* 微秒延时 */

/*====测试以及初始化====*/
void PS2_DebugOnce(void); /*debug测试用*/
void PS2_EnterAnalog(void);/*初始切换模拟模式，比数字模式更精准*/
void PS2_Init(void);

/*====数据交流====*/
typedef struct
{
    uint8_t mode;     /* 工作模式：0x73/0x79=模拟，0x41=数字 */
    uint8_t btn1;     /* B0 SELECT B1 右摇杆按下 B2 左摇杆按下 B3 START B4↑ B5→ B6↓ B7← */
    uint8_t btn2;     /* B0 L2 B1 R2 B2 L1 B3 R1 B4△ B5○ B6× B7□ */
    uint8_t RJoy_LR;  /* 右摇杆 X：0x00 左 … 0xFF 右 */
    uint8_t RJoy_UD;  /* 右摇杆 Y：0x00 上 … 0xFF 下 */
    uint8_t LJoy_LR;  /* 左摇杆 X */
    uint8_t LJoy_UD;  /* 左摇杆 Y */
} JOYSTICK_TypeDef;
int16_t PS2_Axis(uint8_t raw, uint8_t center);/*摇杆实际值重映射*/
uint8_t PS2_Scan(JOYSTICK_TypeDef *js);   /* 返回 1=有效帧，0=无效 */
#endif /* PS2_H */

