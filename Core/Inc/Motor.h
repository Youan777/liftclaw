#ifndef MOTOR_H_
#define MOTOR_H_
#include "main.h"

#define MOTOR_OUT_MAX 100 /*|speed| =< 100*/
#define MOTOR_PWM_DIV 36 /*CRR = |speed| * 36 ， ARR = 3599*/
#define MOTOR_PWM_FULL 3600   /* 满占空比对应的 CCR = ARR+1；反转要用它做减法 */


void Motor_Init(void);
void Motor_Set(int16_t left, int16_t right, uint8_t go);
void Motor_Stop(void);
void Motor_Brake(void);

#endif /* MOTOR_H_ */
