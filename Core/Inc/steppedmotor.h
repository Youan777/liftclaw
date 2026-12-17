
/**
 * @file    motor_test.h
 * @brief   ZDT X42S 最小驱动（X 固件，只发不收）
 */
#ifndef INC_STEPPEDMOTOR_H_
#define INC_STEPPEDMOTOR_H_

#include "main.h"

#define Line_mm  8.0f          //丝杆导程
#define Line_road  210.0f      //运动长度
#define Line_sp    200.0f      //默认速度
#define Line_arr   600.0f      //默认加速度


void Motor_Send(uint8_t code, const uint8_t *data, uint8_t len);

void Stepmotor_Enable(uint8_t en);                  /* 使能/失能 */
void Stepmotor_Stop(void);                          /* 立即停止 */

void Motor_Speed(uint8_t dir, float rpm, uint16_t acc);      /* 速度模式 */
void Motor_PosDeg(uint8_t dir, float deg, float rpm, uint16_t acc, uint8_t mode);  /* 位置模式 */
void MoveTomm(float mm);               /*移动位置*/
void Move_toZero(uint8_t set_zero);      /* 回零模式：*/
void Set_Zero(void);                 /*清零*/
void Motor_Setcurmm(float mm);     //软件清零；

void Stepmotor_ClearStall(void);    //解除堵转，过流，过热保护

#endif /* INC_STEPPEDMOTOR_H_ */
