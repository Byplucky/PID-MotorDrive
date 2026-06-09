#ifndef __PID_H__
#define __PID_H__

typedef struct {
	float Kp;
	float Ki;
	float Kd;
	float speed;
	float realspeed;
	int16_t Location;
	int16_t realLocation;
	float out;
} PID_TypeDef;

void PID_Positional_Update(PID_TypeDef *PID_Structure);
void PID_Incremental_Update(PID_TypeDef *PID_Structure);
void PID_PLocation_Update(PID_TypeDef *PID_Structure);
void PID_ILocation_Update(PID_TypeDef *PID_Structure);
#endif
