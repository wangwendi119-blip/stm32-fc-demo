#include "stm32f10x.h"
#include "OLED.h"
#include "MPU6050.h"
#include "Serial.h"
#include "PWM.h"
#include "Timer.h"
#include "Flight_Control.h"
#include <stdio.h>

int main(void)
{
    int16_t AX, AY, AZ, GX, GY, GZ;
    uint8_t Display_Cnt = 0;

    OLED_Init();
    MPU6050_Init();
    PWM_Init();
    Serial_Init(); // 建议把 Serial.c 里的波特率顺手改成 115200，波形更流畅
    Timer_Init();

    // 静态界面框架
    OLED_ShowString(1, 1, "P:");
    OLED_ShowString(1, 9, "R:");
    OLED_ShowString(2, 1, "M4:   % M1:   %");
    OLED_ShowString(3, 1, "M3:   % M2:   %");
    OLED_ShowString(4, 1, "200Hz CTRL OK");

    while (1)
    {
        if (Control_Flag == 1)
        {
            Control_Flag = 0;

            // 1. 200Hz 核心控制闭环
            MPU6050_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);
            Attitude_Update(AY, -AX, AZ, GY, -GX, GZ);
            Motor_Mix_Output(GY, -GX);

            // 2. 降频至 20Hz (每 50ms) 刷新 OLED 和发送 VOFA+ 波形
            Display_Cnt++;
            if (Display_Cnt >= 10)
            {
                Display_Cnt = 0;

                OLED_ShowSignedNum(1, 3, (int32_t)Att.pitch, 3);
                OLED_ShowSignedNum(1, 11, (int32_t)Att.roll, 3);

                OLED_ShowNum(2, 4,  Motor_PWM[3] / 10, 3); // M4 左前
                OLED_ShowNum(2, 12, Motor_PWM[0] / 10, 3); // M1 右前
                OLED_ShowNum(3, 4,  Motor_PWM[2] / 10, 3); // M3 左后
                OLED_ShowNum(3, 12, Motor_PWM[1] / 10, 3); // M2 右后

                // VOFA+ FireWater 协议：通道0~3分别为 滤波Roll, 滤波Pitch, 原始Roll, 原始Pitch
                printf("%.2f,%.2f,%.2f,%.2f\n", Att.roll, Att.pitch, Att.acc_roll, Att.acc_pitch);
            }
        }
    }
}
