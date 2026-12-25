#include <LPC21xx.H>
#include "delay.h"
#include "CAN_HEADER.h"

#define flame_sensor (1 << 10)      // P0.10 = sensor D0

CAN_MSG m1;

void servo_init(void)
{
    VPBDIV = 1;

    PINSEL0 &= ~(3 << 2);           // P0.1 = PWM3
    PINSEL0 |=  (2 << 2);

    PWMTCR = 0x02;                  // reset
    PWMPR  = 59;                    // 1 MHz tick (PCLK = 60 MHz)
    PWMMR0 = 20000;                 // 20 ms period
    PWMMR3 = 1000;                  // 0 deg
    PWMMCR = 0x02;                  // reset on MR0
    PWMPCR = 0x0800;                // enable PWM3
    PWMLER = 0x09;
    PWMTCR = 0x09;
}

/* active LOW sensor -> change to != 0 if your module is active HIGH */
unsigned int ir_detect(void)
{
    if ((IOPIN0 & flame_sensor) == 0)
	{
        return 1; 
		//PWMMR3 = 0;          // back to 0 deg
         //PWMLER = 0x08;
            
		
		 }
    return 0;
	//else
/*	{
	 PWMMR3 = 1000;          // back to 0 deg
         PWMLER = 0x08;
	} */
}

/* CHANGED: wait 'ms' but keep checking sensor every 10 ms.
   returns 1 if object seen for 3 consecutive reads (debounce) */
unsigned int wait_and_check(unsigned int ms)
{
    unsigned int i, hits = 0;

    for (i = 0; i < (ms / 10); i++)
    {
        delay_ms(10);

        if (ir_detect())
        {
            hits++;
            if (hits >= 3)
                return 1;
        }
        else
        {
            hits = 0;
        }
    }
    return 0;
}

void send_status(unsigned int fire, unsigned int angle)
{
    m1.id   = 0x100;
    m1.dlc  = 8;
    m1.rtr  = 0;
    m1.byteA = fire;
    m1.byteB = angle;
    CAN_tx(m1);
}

int main(void)
{
    unsigned int angles;
    unsigned int angle;

    IODIR0 &= ~flame_sensor;        // input

    servo_init();
    CAN_init();

    angle = 0;
	 angles=0;

    /*while (1)
    {
        locked = 0;

        // SCAN 
        while (angle <= 180)
        {
            PWMMR3 = 1000 + ((angle * 1000) / 180);
            PWMLER = 0x08;

            // CHANGED: 300 ms servo settle, sensor polled during it 
            if (wait_and_check(300))
             {
                locked = 1;
                send_status(1, angle);
                break;              // servo stays here (PWM not changed)
            }

            angle = angle + 5;
        }

        // LOCK MODE - servo holds the same angle 
        while (locked == 1)
        {
            delay_ms(200);

            if (ir_detect() == 0)
            {
                locked = 0;
                send_status(0, angle);
                angle = angle + 20;
            }
        }

        // SWEEP DONE 
        if (angle > 180)
        {
            angle = 0;

            PWMMR3 = 1000;          // back to 0 deg
            PWMLER = 0x08;
            delay_ms(500);          // CHANGED: give servo time to return

            send_status(0, 0);
        }
    }	 */



  
	while(1){
	
	while(angle<=2000){
	//PWMMR3= 1000 + ((angle * 1000) / 180);
	PWMMR3=angle;
	PWMLER=0X08;
	if(((IOPIN0>>10)&1)==0)
	{
	
	send_status(1,angles);
	break;
	}

	angle=angle+500;
	angles=angles+90;
	if(angle>2000)
	{
	angle=0;
	angles=0;
	} 
	delay_ms(1000);
	}
	while(((IOPIN0>>10)&1)==0);
	
}
}	 	