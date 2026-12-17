/*
 * gimbal.h
 *
 *  Created on: 2026年12月10日
 *      Author: ChaoAn
 */

#ifndef INC_GIMBAL_H_
#define INC_GIMBAL_H_

#include "main.h"


/*=========== 云台转动 ===========*/
/*
 * @brief 按住一直转，松手停
 * @param gimbal_cmd  -100~100，0停止；正为逆时针，负为顺时针
 *
 */
void gimbal_turn(int8_t gimbal_cmd);
void gimbal_Init(void);

#endif /* INC_GIMBAL_H_ */
