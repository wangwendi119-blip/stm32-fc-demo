#ifndef __FLIGHT_CONTROL_H
#define __FLIGHT_CONTROL_H

#include "stm32f10x.h"

typedef struct {
    float pitch;      // 互补滤波后的俯仰角
    float roll;       // 互补滤波后的横滚角
    float acc_pitch;  // 加速度计原始俯仰角（用于VOFA+波形对比）
    float acc_roll;   // 加速度计原始横滚角（用于VOFA+波形对比）
} Attitude_t;

extern Attitude_t Att;
extern uint16_t Motor_PWM[4]; // 0:M1右前, 1:M2右后, 2:M3左后, 3:M4左前

void Attitude_Update(int16_t ax, int16_t ay, int16_t az, int16_t gx, int16_t gy, int16_t gz);
void Motor_Mix_Output(int16_t gx, int16_t gy);

#endif