
/**
 * @file    motor_test.h
 * @brief   ZDT X42S 最小驱动（X 固件，只发不收）
 */
#ifndef INC_STEPPEDMOTOR_H_
#define INC_STEPPEDMOTOR_H_

#include "main.h"

void Motor_Send(uint8_t code, const uint8_t *data, uint8_t len);

void Stepmotor_Enable(uint8_t en);                  /* 使能/失能 */
void Stepmotor_Stop(void);                          /* 立即停止 */

/* 速度模式：rpm 转速(RPM)，acc 加速度(RPM/S) */
void Motor_Speed(uint8_t dir, float rpm, uint16_t acc);

/* 位置模式：deg 角度(360=一圈)，rpm 最大速度(RPM)，acc 加速度(RPM/S)
 * mode：0 相对上一目标 / 1 绝对坐标 / 2 相对当前位置 */
void Motor_PosDeg(uint8_t dir, float deg, float rpm,
                  uint16_t acc, uint8_t mode);

void MoveTomm(float mm);                         /*移动位置*/

/*回零  回零模式：00单圈就近回零 01单圈方向回零 02无限位碰撞回零
 *    03限位回零 04回到绝对位置坐标零点*/

void Move_toZero(uint8_t set_zero);
void Set_Zero(void);             /*清零*/

void Motor_Setcurmm(float mm);     //软件清零；

#endif /* INC_STEPPEDMOTOR_H_ */
