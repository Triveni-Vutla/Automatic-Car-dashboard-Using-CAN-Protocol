/*
 * File:   ECU2Main.c
 * Author: Triveni
 *
 * Created on 16 December, 2025, 1:24 PM
 */


#include <xc.h>
#include"can2.h"
#include"adc2.h"
#include"ecumain2.h"
void init_config(void);
void init_config(void)
{
	/* Initialize Matrix Keypad */
	//init_matrix_keypad();
	/* Initialize CAN module */
	init_can();
	/* Set buzzer as output */
    init_adc();
    TRISC=TRISC |0X0F;
}
void main()
{
    init_config();
    long speed;
    int gear=0;
    unsigned char key=0;
    unsigned char stringspeed[4];
    unsigned char gearchar[7]={'0','1','2','3','4','5','R'};
	while (1)
	{ 
        speed=read_adc(CHANNEL4);
        speed=speed*0.097751711;
        
        stringspeed[0]=(speed/100)+'0';
        stringspeed[1]=((speed/10) %10)+'0';
        stringspeed[2]=(speed %10)+'0';
        stringspeed[3]='\0';
        
        can_transmit(RPM_MSG_ID,stringspeed,4);
        for(long delay=5000;delay--;);
        
        // gear values
        key=edgetrigger();
        if(key==SWITCH1)
        {
            if(gear>=0 && gear<6)
            gear=gear++;
        }
        else if(key==SWITCH2)
        {
            if(gear>0)
            gear=gear--;
        }
        char gearmessage=gearchar[gear];
        can_transmit(GEAR_MSG_ID,&gearmessage,1);
        for(long delay=5000;delay--;);
    }
        
        
}
