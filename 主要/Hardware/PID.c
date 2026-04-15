#include "stm32f10x.h"                  // Device header
#include "PID.h"
#include <math.h>

void PID_update(PID_t* p)
{
    p->Error1 = p->Error0;
    p->Error0 = p->Target - p->Actual;

    if(p->Ki != 0)
    {
        p->ErrorInt += p->Error0;
    }
    else
    {
        p->ErrorInt = 0;
    }

    p->Out = p->Kp * p->Error0
           + p->Ki * p->ErrorInt
           + p->Kd * (p->Error0 - p->Error1);

    if(p->Out > p->OutMax) {p->Out = p->OutMax;}
    if(p->Out < p->OutMin) {p->Out = p->OutMin;}
    
}

void PID_update_Differential_First(PID_t* p, uint16_t Differential_First)
{
    p->Error1 = p->Error0;
    p->Error0 = p->Target - p->Actual;

    if(p->Ki != 0)
    {
		if(fabs(p->Error0) <= Differential_First)
		{
			 p->ErrorInt += p->Error0;
		}
		else
		{
			p->ErrorInt = 0;
		}
    }
    else
    {
        p->ErrorInt = 0;
    }
	
    p->Out = p->Kp * p->Error0
           + p->Ki * p->ErrorInt
           + p->Kd * (p->Error0 - p->Error1);

    if(p->Out > p->OutMax) {p->Out = p->OutMax;}
    if(p->Out < p->OutMin) {p->Out = p->OutMin;}
    
}


