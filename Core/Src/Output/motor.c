#include "Motor.h"
#include "tim.h"

/* 左轮：PWM = PB1 (TIM3_CH4)，方向 = L_IN2 (PB10)
 * 右轮：PWM = PB0 (TIM3_CH3)，方向 = R_IN2 (PB11)
 * 正转：方向脚=0，CCR = s
 * 反转：方向脚=1，CCR = MOTOR_PWM_FULL - s  （刹车斩波，见 §3.2.1）
 */

#define L_PWM_CH   TIM_CHANNEL_4
#define R_PWM_CH   TIM_CHANNEL_3

static int16_t Motor_Clamp(int16_t v)/*锁死上下限，防止抽风*/
{
	if (v > MOTOR_OUT_MAX)v = MOTOR_OUT_MAX;
	else if(v < -MOTOR_OUT_MAX) v = -MOTOR_OUT_MAX;
    return v;
}

static void Motor_SetOne(int16_t speed, uint32_t ch,GPIO_TypeDef *dirPort, uint16_t dirPin,uint8_t go)
{
	speed = Motor_Clamp(speed);
    int32_t s = (speed > 0 ? speed : -speed) * MOTOR_PWM_DIV;
    if(speed == 0 )
    {
    	if(go){

    		HAL_GPIO_WritePin(dirPort, dirPin, GPIO_PIN_RESET);
    		__HAL_TIM_SET_COMPARE(&htim3, ch, 0);
    	}
    	else {
    		HAL_GPIO_WritePin(dirPort, dirPin, GPIO_PIN_SET);
    		__HAL_TIM_SET_COMPARE(&htim3, ch, MOTOR_PWM_FULL);
    	}

    }
    else if(speed > 0){
    	HAL_GPIO_WritePin(dirPort, dirPin, GPIO_PIN_RESET);
    	__HAL_TIM_SET_COMPARE(&htim3, ch, s);
    }
    else {
    	HAL_GPIO_WritePin(dirPort, dirPin, GPIO_PIN_SET);
    	__HAL_TIM_SET_COMPARE(&htim3, ch, (MOTOR_PWM_FULL - s));
    }
}

void Motor_Init(void)
{
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
    TIM3->CCMR1 &= ~(TIM_CCMR1_OC1PE | TIM_CCMR1_OC2PE);
    TIM3->CCMR2 &= ~(TIM_CCMR2_OC3PE | TIM_CCMR2_OC4PE);
    Motor_Stop();
}

void Motor_Stop(void)
{
    Motor_SetOne(0, L_PWM_CH, L_IN2_GPIO_Port, L_IN2_Pin, 1);
    Motor_SetOne(0, R_PWM_CH, R_IN2_GPIO_Port, R_IN2_Pin, 1);
}

void Motor_Set(int16_t left, int16_t right, uint8_t go)
{
	left = Motor_Clamp(left);
	right = Motor_Clamp(right);
    Motor_SetOne(left, L_PWM_CH, L_IN2_GPIO_Port, L_IN2_Pin, go);
    Motor_SetOne(right, R_PWM_CH, R_IN2_GPIO_Port, R_IN2_Pin, go);
}

void Motor_Brake(void)/*信号丢失或故障*/
{
    Motor_SetOne(0, L_PWM_CH, L_IN2_GPIO_Port, L_IN2_Pin, 0);
    Motor_SetOne(0, R_PWM_CH, R_IN2_GPIO_Port, R_IN2_Pin, 0);
}
