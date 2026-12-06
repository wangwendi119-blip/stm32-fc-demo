#include "stm32f10x.h"                  // Device header
#include "Flight_Control.h"
#include "PWM.h"
#include <math.h>

#define RAD_TO_DEG  57.2957795f
#define DT          0.005f        // 5ms (200Hz)
#define ALPHA       0.98f         // 互补滤波权重

Attitude_t Att = {0.0f, 0.0f, 0.0f, 0.0f};
uint16_t Motor_PWM[4] = {0, 0, 0, 0};

void Attitude_Update(int16_t ax, int16_t ay, int16_t az, int16_t gx, int16_t gy, int16_t gz)
{
    float gyro_x = (float)gx / 16.4f;
    float gyro_y = (float)gy / 16.4f;
    (void)gz; // 预留偏航轴，消除未使用参数警告

    Att.acc_roll  = atan2f((float)ay, (float)az) * RAD_TO_DEG;
    Att.acc_pitch = -atan2f((float)ax, sqrtf((float)ay * ay + (float)az * az)) * RAD_TO_DEG;

    Att.roll  = ALPHA * (Att.roll  + gyro_x * DT) + (1.0f - ALPHA) * Att.acc_roll;
    Att.pitch = ALPHA * (Att.pitch + gyro_y * DT) + (1.0f - ALPHA) * Att.acc_pitch;
}

static uint16_t Clamp_PWM(int32_t val, uint16_t min_val, uint16_t max_val)
{
    if (val < min_val) return min_val;
    if (val > max_val) return max_val;
    return (uint16_t)val;
}

void Motor_Mix_Output(int16_t gx, int16_t gy)
{
    float Kp = 4.5f;
    float Kd = 0.15f;
    float gyro_x = (float)gx / 16.4f;
    float gyro_y = (float)gy / 16.4f;

    float roll_out  = Kp * (0.0f - Att.roll)  - Kd * gyro_x;
    float pitch_out = Kp * (0.0f - Att.pitch) - Kd * gyro_y;

    int32_t base_throttle = 300; // 基础悬停油门 (30%亮度)

    Motor_PWM[0] = Clamp_PWM(base_throttle - (int32_t)roll_out + (int32_t)pitch_out, 0, 1000); // M1 右前
    Motor_PWM[1] = Clamp_PWM(base_throttle - (int32_t)roll_out - (int32_t)pitch_out, 0, 1000); // M2 右后
    Motor_PWM[2] = Clamp_PWM(base_throttle + (int32_t)roll_out - (int32_t)pitch_out, 0, 1000); // M3 左后
    Motor_PWM[3] = Clamp_PWM(base_throttle + (int32_t)roll_out + (int32_t)pitch_out, 0, 1000); // M4 左前

    // 若 LED 为低电平点亮（共阳接法），把下面改为 1000 - Motor_PWM[x] 即可
    PWM_SetCompare1(Motor_PWM[0]);
    PWM_SetCompare2(Motor_PWM[1]);
    PWM_SetCompare3(Motor_PWM[2]);
    PWM_SetCompare4(Motor_PWM[3]);
}