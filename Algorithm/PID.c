#include "stm32f10x.h" // Device header
#include "PID.h"
#include "Motor.h"
#include <math.h>
#include "Encode.h"
#define EPSILON 0.00001

/* ===== 改进算法参数（按实际效果调整）===== */
#define SPEED_INTEGRAL_MAX 2000.0f   // 定速环：积分限幅上限，防止积分饱和
#define LOC_INTEGRAL_SEP   200.0f    // 定位环：积分分离阈值，|误差|大于此值时停止积分
#define LOC_INTEGRAL_MAX   3000.0f   // 定位环：积分限幅兜底
#define INCOMP_DIFF_ALPHA  0.7f      // 不完全微分滤波系数（0~1，越大越平滑但越迟钝）
/*
	@brief:位置式PID
	@arg:
	@retval:
*/

void PID_Positional_Update(PID_TypeDef *PID_Structure){
	static volatile float Error0 = 0,Error1,ErrorIn;
	PID_Structure->realspeed = Encode_GetSpeed();
	Error1 = Error0;
	Error0 = PID_Structure->speed - PID_Structure->realspeed;
	if(fabs(PID_Structure->Ki) > EPSILON){
		ErrorIn += Error0;
		/* 积分限幅：把累加值钳在 ±SPEED_INTEGRAL_MAX，防止积分饱和导致急停冲满 */
		if(ErrorIn > SPEED_INTEGRAL_MAX){ ErrorIn = SPEED_INTEGRAL_MAX; }
		if(ErrorIn < -SPEED_INTEGRAL_MAX){ ErrorIn = -SPEED_INTEGRAL_MAX; }
	}
	else{
		ErrorIn = 0 ;
	}
	PID_Structure ->out = PID_Structure->Kp * Error0 + PID_Structure->Ki * ErrorIn + PID_Structure->Kd * (Error0 - Error1);
	if(PID_Structure ->out > 100){
		PID_Structure ->out  = 100;
	}
	if(PID_Structure ->out < -100){
		PID_Structure ->out  = -100;
	}
	Motor_SetSpeed(PID_Structure ->out);
}
	
/*
	@brief:增量式PID
	@arg:
	@retval:
*/
void PID_Incremental_Update(PID_TypeDef *PID_Structure){
	static volatile float In_Error0 = 0,In_Error1=0,In_Error2=0;
	PID_Structure->realspeed = Encode_GetSpeed();
	In_Error2 = In_Error1;
	In_Error1 = In_Error0;
	In_Error0 = PID_Structure->speed - PID_Structure->realspeed;
	PID_Structure ->out += PID_Structure->Kp * (In_Error0 - In_Error1) + PID_Structure->Ki * In_Error0 + PID_Structure->Kd * (In_Error0 - 2*In_Error1 + In_Error2);
	if(PID_Structure ->out > 100){
		PID_Structure ->out  = 100;
	}
	if(PID_Structure ->out < -100){
		PID_Structure ->out  = -100;
	}
	Motor_SetSpeed(PID_Structure ->out);
}
	
/*
	@brief:位置式PID 定位控制
	@arg:
	@retval:
*/


void PID_PLocation_Update(PID_TypeDef *PID_Structure){
	static volatile float Error0 = 0,Error1,ErrorIn;
	static volatile float LastReal = 0;   // 上一拍的实际位置，用于微分先行
	static volatile float DiffLast = 0;    // 上一拍的微分输出，用于不完全微分
	float Diff;
	PID_Structure->realLocation += Encode_GetSpeed();
	Error1 = Error0;
	Error0 = PID_Structure->Location - PID_Structure->realLocation;

	/* 积分分离：误差大时不积分（只靠 PD 快速逼近），误差进入阈值内才启用积分消静差。
	   再叠加积分限幅兜底，防止饱和。 */
	if(fabs(PID_Structure->Ki) > EPSILON && fabs(Error0) < LOC_INTEGRAL_SEP){
		ErrorIn += Error0;
		if(ErrorIn > LOC_INTEGRAL_MAX){ ErrorIn = LOC_INTEGRAL_MAX; }
		if(ErrorIn < -LOC_INTEGRAL_MAX){ ErrorIn = -LOC_INTEGRAL_MAX; }
	}
	else{
		ErrorIn = 0 ;
	}

	/* 微分先行：对“实际位置”微分而非对误差微分，避免设定值(变阻器)突变时微分尖峰。
	   实际位置增大本应使误差减小，故取负号。 */
	Diff = -(PID_Structure->realLocation - LastReal);
	LastReal = PID_Structure->realLocation;
	/* 不完全微分：对微分项一阶低通滤波，抑制编码器噪声被微分放大 */
	Diff = DiffLast * INCOMP_DIFF_ALPHA + Diff * (1 - INCOMP_DIFF_ALPHA);
	DiffLast = Diff;

	PID_Structure ->out = PID_Structure->Kp * Error0 + PID_Structure->Ki * ErrorIn + PID_Structure->Kd * Diff;
	if(PID_Structure ->out > 100){
		PID_Structure ->out  = 100;
	}
	if(PID_Structure ->out < -100){
		PID_Structure ->out  = -100;
	}
	Motor_SetSpeed(PID_Structure ->out);
}

/*
	@brief:增量式PID 定位控制
	@arg:
	@retval:
*/
void PID_ILocation_Update(PID_TypeDef *PID_Structure){
	static volatile float In_Error0 = 0,In_Error1=0,In_Error2=0;
	PID_Structure->realLocation += Encode_GetSpeed();
	In_Error2 = In_Error1;
	In_Error1 = In_Error0;
	In_Error0 = PID_Structure->Location - PID_Structure->realLocation;
	PID_Structure ->out += PID_Structure->Kp * (In_Error0 - In_Error1) + PID_Structure->Ki * In_Error0 + PID_Structure->Kd * (In_Error0 - 2*In_Error1 + In_Error2);
	if(PID_Structure ->out > 100){
		PID_Structure ->out  = 100;
	}
	if(PID_Structure ->out < -100){
		PID_Structure ->out  = -100;
	}
	Motor_SetSpeed(PID_Structure ->out);
}