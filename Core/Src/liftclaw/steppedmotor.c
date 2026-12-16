/**
 * @file    motor_test.c
 * @brief   ZDT X42S 最小驱动（X 固件，只发不收）
 *
 * 帧格式：[地址][功能码][数据...][0x6B]
 *
 * X 固件的单位：
 *   速度    0.1RPM   例：100RPM 发 1000
 *   加速度  RPM/S    例：500 表示每秒增加 500RPM
 *   位置    0.1°     例：一圈 360° 发 3600
 *
 * 。
 */
#include "steppedmotor.h"

#include "usart.h"

#define MOTOR_ADDR   1                 /* 电机地址，出厂默认 1 */

/* ==================== 底层收发 ==================== */
/**
 * @brief  发送一帧命令
 * @param  code 功能码
 * @param  data 数据区首地址
 * @param  len  数据区长度
 */
void Motor_Send(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t frame[20];
    uint8_t i = 0;

    frame[i++] = MOTOR_ADDR;
    frame[i++] = code;
    for (uint8_t k = 0; k < len; k++) {
        frame[i++] = data[k];
    }
    frame[i++] = 0x6B;                 /* 固定校验 */

    HAL_UART_Transmit(&huart2, frame, i, 100);
}

/* ==================== 通用命令 ==================== */

/* 01 F3 AB en 00 6B */
void Stepmotor_Enable(uint8_t en)
{
    uint8_t d[3] = { 0xAB, en ? 0x01 : 0x00, 0x00 };     //en为1使能，为0失能
    Motor_Send(0xF3, d, 3);
}

/* 01 FE 98 00 6B */
void Stepmotor_Stop(void)
{
    uint8_t d[2] = { 0x98, 0x00 };
    Motor_Send(0xFE, d, 2);
}

/* ==================== 速度模式 ==================== */
/**
 * 01 F6 dir accH accL spH spL sync 6B
 *
 * @param dir 0 = 正转（逆时针），1 = 反转（顺时针）
 * @param rpm 转速，单位 RPM（函数内部 ×10 转成 0.1RPM）
 * @param acc 加速度，单位 RPM/S（例如 500 = 每秒加 500RPM）
 */
void Motor_Speed(uint8_t dir, float rpm, uint16_t acc)
{
    uint16_t sp = (uint16_t)(rpm * 10.0f + 0.5f);   /* 四舍五入转成 0.1RPM */
    if (sp > 30000) sp = 30000;                     /* 协议上限 */

    uint8_t d[6] = { dir ? 0x01 : 0x00,
                     (uint8_t)(acc >> 8), (uint8_t)acc,
                     (uint8_t)(sp >> 8),  (uint8_t)sp,
                     0x00 };
    Motor_Send(0xF6, d, 6);
}

/* ==================== 位置模式 ==================== */
/**
 * 01 FD dir accH accL decH decL spH spL p3 p2 p1 p0 mode sync 6B
 *
 * @param dir  0 = 正转（逆时针） 向上 ，1 = 反转（顺时针） 向下
 * @param deg  走多少度（360 = 一圈；导程 8mm 时 1mm = 45°）
 * @param rpm  最大速度，单位 RPM
 * @param acc  加速度，单位 RPM/S（加、减速都用这个值）
 * @param mode 0 相对上一目标 / 1 绝对坐标 / 2 相对当前位置
 */
void Motor_PosDeg(uint8_t dir, float deg, float rpm, uint16_t acc, uint8_t mode)
{
    uint16_t sp  = (uint16_t)(rpm * 10.0f + 0.5f);
    if (sp > 30000) sp = 30000;

    uint32_t pos = (uint32_t)(deg * 10.0f + 0.5f);  /* 四舍五入转成 0.1° */

    uint8_t d[13] = { dir ? 0x01 : 0x00,
                      (uint8_t)(acc >> 8), (uint8_t)acc,      /* 加速加速度 */
                      (uint8_t)(acc >> 8), (uint8_t)acc,      /* 减速加速度 */
                      (uint8_t)(sp >> 8),  (uint8_t)sp,
                      (uint8_t)(pos >> 24), (uint8_t)(pos >> 16),
                      (uint8_t)(pos >> 8),  (uint8_t)pos,
                      mode, 0x00 };
    Motor_Send(0xFD, d, 13);
}

/* ==================== 移动位置 ==================== */
/**
 * * @brief 绝对位置
 */
#define Line_mm  8.0f          //丝杆导程
#define Line_road  230.0f      //运动长度
#define Line_sp    200.0f      //默认速度
#define Line_arr   600.0f      //默认加速度

static float cur_mm;           //当前位置

void MoveTomm(float mm)
{
  if(mm <0.0f) mm=0.0f;
  if(mm >Line_road)	mm=Line_road;

  float deg= (mm/Line_mm)*360.0f;
  uint8_t dir= (mm >=cur_mm)? 1:0;    //根据离目标距离判断正转反转

  Motor_PosDeg(dir,deg,Line_sp,Line_arr,1);

  cur_mm=mm;
}

void Motor_Setcurmm(float mm)  {cur_mm=mm;}    //软件回零；


/* ==================== 触发回零 ==================== */
/**
 * 01 9A set_zero 6B
 *
 * @param set_zero  回零模式：00单圈就近回零 01单圈方向回零 02无限位碰撞回零
 *                     03限位回零 04回到绝对位置坐标零点
 */
void Move_toZero(uint8_t set_zero)
{
   uint8_t d[2]={set_zero,0x00};
   Motor_Send(0x9A, d, 2);
}


/* ==================== 设置零点 ==================== */
void Set_Zero(void)
{
	uint8_t d=0x6D;
	Motor_Send(0x0A,&d,1);
	Motor_Setcurmm(0.0f);
}
