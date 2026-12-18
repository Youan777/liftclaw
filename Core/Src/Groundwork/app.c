#include"app.h"
#include "claw.h"
#include "gimbal.h"
#include "steppedmotor.h"
#include "taunt.h"

int16_t throttle = 0;
int16_t steering = 0;
uint8_t link_ok = 0;

Ps2Buttons_t g_btn;
uint8_t g_armed = 0;      /* 上电默认锁定 */
uint8_t g_estop = 0;

static uint8_t prev_start  = 0,prev_select = 0;
static uint32_t last_ok_tick = 0;
static int16_t s_l_out = 0;   /* 上一周期实际下发的左右轮（斜坡状态） */
static int16_t s_r_out = 0;

extern int8_t gimbal_cmd;

char buf[96];
AppDbg_t g_dbg;
JOYSTICK_TypeDef js;              /*遥控数据读取*/

static uint8_t Edge(uint8_t now, uint8_t last)/*边沿检测按钮状态*/
{
    return (now == 1) && (last == 0);
}
/*============================遥控函数============================*/
static void ReadButtons(const JOYSTICK_TypeDef *p)/*除摇杆外按键重映射*/
{
    g_btn.select   = (p->btn1 & 0x01) != 0;
    g_btn.r3       = (p->btn1 & 0x02) != 0;
    g_btn.l3       = (p->btn1 & 0x04) != 0;
    g_btn.start    = (p->btn1 & 0x08) != 0;
    g_btn.up       = (p->btn1 & 0x10) != 0;
    g_btn.right    = (p->btn1 & 0x20) != 0;
    g_btn.down     = (p->btn1 & 0x40) != 0;
    g_btn.left     = (p->btn1 & 0x80) != 0;
    g_btn.l2       = (p->btn2 & 0x01) != 0;
    g_btn.r2       = (p->btn2 & 0x02) != 0;
    g_btn.l1       = (p->btn2 & 0x04) != 0;
    g_btn.r1       = (p->btn2 & 0x08) != 0;
    g_btn.triangle = (p->btn2 & 0x10) != 0;
    g_btn.circle   = (p->btn2 & 0x20) != 0;
    g_btn.cross    = (p->btn2 & 0x40) != 0;
    g_btn.square   = (p->btn2 & 0x80) != 0;
}

void App_PS2_Update(const JOYSTICK_TypeDef *p_js, uint8_t scan_ok)/*用于更新按键以及摇杆数据并重映射*/
{
	ReadButtons(p_js);/*按键重映射*/
	/* 「刚按下」才触发，按住不放不会重复 */
	if (Edge(g_btn.start, prev_start))
	{
	    g_armed = 1;    /* START：解锁 */
	    g_estop = 0;    /* 同时清急停 */
	}

	if (Edge(g_btn.select, prev_select))
	{
	    g_estop = 1;    /* SELECT：急停锁存，直到再按 START */
	}

	/* 记住这一帧，下一帧才能和它比较 */
	prev_start  = g_btn.start;
	prev_select = g_btn.select;

    if (scan_ok)
    {
    	last_ok_tick = HAL_GetTick();
        throttle = -PS2_Axis(p_js->LJoy_UD, PS2_CENTER_LY);  /* 左摇杆向上=前进 */
        steering =  PS2_Axis(p_js->LJoy_LR, PS2_CENTER_LX);  /* 左摇杆向右=正 */
        link_ok  = 1;
    }
    else if (HAL_GetTick() - last_ok_tick >= 150) /*150ms没信号，停止油门与转向。防止丢信号，在信号正常后会恢复*/
        {
            throttle = 0;
            steering = 0;
            link_ok  = 0;
            g_armed = 0;/*失联时上锁*/
        }
    /* 门控放最后：未解锁或急停，一律零输出 */
       if (!g_armed || g_estop)
       {
           throttle = 0;
           steering = 0;
       }
}

void PS2_Poll(void)
{
	uint8_t ok = PS2_Scan(&js);
	App_PS2_Update(&js,ok);//重映射
}
void Data_Send(void)
{
	int n = snprintf(buf, sizeof buf,
	                     "%d,%d,%d,%d,%ld,%ld,%ld,%ld\n",
	                     throttle, steering,
	                     g_dbg.duty_l, g_dbg.duty_r,
	                     (long)g_dbg.act_l, (long)g_dbg.act_r,(long)g_dbg.tgt_l, (long)g_dbg.tgt_r);
	    HAL_UART_Transmit(&huart1, (uint8_t*)buf, (uint16_t)n, 100);
}
/* 精细档：转向优先 */
static void Drive_MixFine(int16_t v, int16_t w, int16_t *pL, int16_t *pR)/*精细控制档*/
{
    int32_t vs, ws, room, vf, s;

    vs = (int32_t)v * DRIVE_FINE_MAX / 100;
    ws = (int32_t)w * DRIVE_FINE_MAX / 100;

    /* 	  转向优先：把油门往 0 缩，腾位置给转向；w 不许动
     *    |v| 最多只能占到 (上限 - |w|)
     *    把 |v| 压到不超过 room，保留原来的符号
     */
    room = DRIVE_FINE_MAX - (ws < 0 ? -ws : ws);
    vf  = (vs < 0) ? -vs : vs;
    s    = (vs < 0) ? -1 : 1;
    if (vf > room) vf = room;
    vf= (int16_t)(s * vf);

    *pL = (int16_t)(vf + ws);
    *pR = (int16_t)(vf - ws);
}

/* 油门档：等比缩放 */
static void Drive_MixPower(int16_t v, int16_t w, int16_t *pL, int16_t *pR)
{
    int32_t l = (int32_t)v + w;
    int32_t r = (int32_t)v - w;
    int32_t m = (l < 0) ? -l : l;
    int32_t n = (r < 0) ? -r : r;
    if (n > m) m = n;


    if (m > MOTOR_OUT_MAX)
    {
    	l = l * MOTOR_OUT_MAX / m;
    	r = r * MOTOR_OUT_MAX / m;
    }

    *pL = (int16_t)l;
    *pR = (int16_t)r;
}
/*============================斜坡（开环变化率限制）============================*/
static int16_t RampToward(int16_t cur, int16_t target)//限制变化率
{
    if(target - cur > DRIVE_SLEW) cur += DRIVE_SLEW;
    else if(cur - target > DRIVE_SLEW)cur -= DRIVE_SLEW;
    else cur = target;
    return cur;
}

/*============================电机函数============================*/
void MotorUpdate(void)
{
	int16_t left, right;
	uint8_t go;

    if (!g_armed || g_estop || !link_ok)   /* 第一道门 */
    {
    	s_l_out = 0;s_r_out = 0;
        Motor_Brake();        /* 急停/失联必须刹车；滑行会让车继续溜出去 */
        return;
    }
    go = g_btn.l2;
    if(!go) Drive_MixFine (throttle, steering, &left, &right);
    else 	 Drive_MixPower(throttle, steering, &left, &right);

    /* 百分比 -> 指令频率（仅遥测显示，开环不用于控制） */
     int32_t tgt_hz[2];
     tgt_hz[M_Leftside]  = (int32_t)left  * FREQ_FULL_PER_PCT;
     tgt_hz[M_Rightside] = (int32_t)right * FREQ_FULL_PER_PCT;
     g_dbg.tgt_l = tgt_hz[M_Leftside];/*debug的目标值*/
     g_dbg.tgt_r = tgt_hz[M_Rightside];

    s_l_out = RampToward(s_l_out, left);
    s_r_out = RampToward(s_r_out, right);
        Motor_Set(s_l_out, s_r_out, go);  /* 精细档松杆刹车(1)，油门档松杆滑行(0) */
        g_dbg.duty_l = s_l_out;
        g_dbg.duty_r = s_r_out;
        g_dbg.act_l  = Encoder_GetFreq(M_Leftside);
        g_dbg.act_r  = Encoder_GetFreq(M_Rightside);
}

/*============================ 爪子函数 ============================*/
void claw_Update(void)
{
	uint8_t enable = (g_armed && !g_estop && link_ok);

	static uint8_t last_square = 0;
	static uint8_t square_open = 1;   //默认打开
	uint8_t square_edge = Edge(g_btn.square, last_square);
	last_square = g_btn.square;

	if(enable && square_edge)
	{
		square_open = !square_open;
		if(square_open) claw_on();
		else claw_off();
	}
}

/*============================ 云台函数 ============================*/
/*
 * 按住L1一直逆时针转，按住R1一直顺时针转
 */
#define GIMBAL_STICK_MAX   20      // 右摇杆满幅时的速度 = 最大速度的 50%，数值越小越精细

void gimbal_Update(void)
{
	uint8_t enable = (g_armed && !g_estop && link_ok);
	gimbal_cmd = 0;

	if(enable)
	{
       if (g_btn.l1 || g_btn.r1)
	 {
		     /* L1 / R1：粗调，满速 */
		if (g_btn.l1 && !g_btn.r1)
		  {
		     gimbal_cmd = 100;       //逆时针，满速
		  }
		  else if (!g_btn.l1 && g_btn.r1)
		  {
			 gimbal_cmd = -100;      //顺时针，满速
		  }
		  else
		  {
			 gimbal_cmd = 0;         //两个同时按，停止
		  }
		} else
		{
			gimbal_cmd = -PS2_Axis(js.RJoy_LR, PS2_CENTER_RX);
			gimbal_cmd = gimbal_cmd * GIMBAL_STICK_MAX / 100;   //按比例精细控制速度
		}
	}

	gimbal_turn(gimbal_cmd);
}

/*============================丝杆函数============================*/

#define Lift_speed     40.0f   //摇杆推满时速度mm/s
#define Lift_period    20.0f    //调用周期20ms
#define Lift_rpm       (Lift_speed * 60.0f / Line_mm)
#define Lift_acc       3000.0f

void Lift_Update(void)
{
	uint8_t enable = (g_armed && !g_estop && link_ok);
	static float target_mm=0.0f;
	static int16_t last_cmd = 0;    //既用于显示摇杆状态，来决定是否解除堵转保护，也保存上次的cmd

	//失联，急停，未解锁停下
	if(!enable)
	{
		Stepmotor_Stop();
		last_cmd = 0;
		return;
	}

    /*按键固定高度*/
	if(enable)
	{
		/*右摇杆手动控制上下*/
		int16_t cmd = PS2_Axis(js.RJoy_UD, PS2_CENTER_RY);
		if(cmd!=0)        //推摇杆
		 {
			float Delta =  (float)cmd * Lift_speed * (Lift_period/1000.0f) /100.0f;
			float next_mm = target_mm + Delta;

			if(next_mm<0.0f) next_mm = 0.0f;
			if(next_mm>Line_road) next_mm = Line_road;

			if(target_mm == next_mm)      //限幅，当到位时即使再推也不会动
			{
				Stepmotor_Stop();
				last_cmd=0;
			}else
			{
				if(last_cmd==0)     //重新推杆，last_cmd上一周其为0
				{
				 Stepmotor_ClearStall();     //解除可能的堵转锁存保护
				}
				 target_mm = next_mm;
				 Motor_Setcurmm(target_mm);     //记录手动推杆后的位置，用于上面固定高度

				 float rpm = (float)((cmd > 0) ? cmd : -cmd) * Lift_rpm / 100.0f;
				 uint8_t dir = (cmd > 0) ? 1 : 0;   /* 下=1，上=0 */
				 Motor_Speed(dir, rpm, (uint16_t)Lift_acc);
				 last_cmd = cmd;
			}
		  }else if(last_cmd != 0)         //松手判断。cmd为0，last_cmd还在上一周其，不为0
		   {
			   Stepmotor_Stop();         //松手立刻停
			   last_cmd = 0;
		   }
	}
}

/*============================ 嘲讽函数 ============================*/
void taunt_Update(void)
{
	uint8_t enable = (g_armed && !g_estop && link_ok);

	static uint8_t last_triangle = 0;
	static uint8_t state = 0;          //开始时关嘲讽
	uint8_t triangle_edge = Edge(g_btn.triangle, last_triangle);
	last_triangle = g_btn.triangle;

	if(enable && triangle_edge)
	{
		state = !state;
		if(state)
		{
			taunt_start();    //嘲讽函数
		}
	}
	if(state)
	{
		taunt();
	}
}

/*============================编码器函数============================*/
