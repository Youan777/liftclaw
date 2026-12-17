#ifndef INC_APP_H_
#define INC_APP_H_

#include"ps2.h"
#include"main.h"
#include"usart.h"
#include "Motor.h"
#include "claw.h"
#include "gimbal.h"
#include "steppedmotor.h"


#define DRIVE_FINE_MAX   70   /* 精细档轮子输出上限(%)。等待实车测试中*/
#define DRIVE_POWER_MAX   100   /* 油门档轮子输出上限(%)。等待实车测试中*/
#define DRIVE_SLEW   50     /* 每个控制周期最多变化几个单位（1 = 满量程 100） */

typedef struct
{
    uint8_t select, start, l3, r3;
    uint8_t up, right, down, left;
    uint8_t l1, r1, l2, r2;
    uint8_t triangle, circle, cross, square;
} Ps2Buttons_t;

extern int16_t throttle;
extern int16_t steering;
extern uint8_t link_ok;

extern Ps2Buttons_t g_btn;
extern uint8_t g_armed;   /* 1=已解锁（START 触发） */
extern uint8_t g_estop;   /* 1=急停锁存（SELECT 触发） */

/* 每个按键的状态（1=按下），每帧更新*/



void App_PS2_Update(const JOYSTICK_TypeDef *p_js, uint8_t scan_ok);  /* 每帧调用 */
void PS2_USART_Show(void);
void PS2_USART(void);
void MotorUpdate(void);

void claw_Update(void);
void gimbal_Update(void);
void Lift_Update(void);
void taunt_Update(void);

#endif /* INC_APP_H_ */
