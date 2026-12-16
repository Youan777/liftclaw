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
 * @param dir  为+1顺时针转，-1逆时针转
 *
 */
void gimbal_turn(int8_t dir);
void gimbal_Init(void);

#endif /* INC_GIMBAL_H_ */
