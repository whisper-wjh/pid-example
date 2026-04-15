#ifndef __PID_H
#define __PID_H

typedef struct {
    float Target;
    float Actual;
    float Out;

    float Kp;
    float Ki;
    float Kd;

    float Error0;
    float Error1;
    float ErrorInt;

    float OutMax;
    float OutMin;
} PID_t;

void PID_update(PID_t* p);
void PID_update_Differential_First(PID_t* p, uint16_t Differential_First);

#endif
