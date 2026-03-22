/*
* File:   ECUMAIN.c
* Author: Triveni
*
* Created on 5 December, 2025, 4:23 PM
*/

#include <xc.h>
#include"ecu1head.h"
#include"can1.h"
#include"CLCD.h"
#include"ADC1.h"

void init_config(void)
{
	/* Initialize Matrix Keypad */
	//init_matrix_keypad();
	/* Initialize CLCD module */
	//init_clcd();
	/* Initialize CAN module */
	init_can();
	/* Set buzzer as output */
     init_adc();
     TRISC=TRISC |0X0F;
     
    
}
void main(void) 
{
    init_config();
    long rpm;
    unsigned char indicator;
  

  
    unsigned char key=0;
    unsigned char stringrpm[5];
	while (1)
	{ 
        rpm=read_adc(CHANNEL4);
        rpm=rpm*5.86511;
        
        stringrpm[0]=(rpm/1000)+'0';
        stringrpm[1]=((rpm/100) %10)+'0';
        stringrpm[2]=((rpm/10) %10)+'0';
        stringrpm[3]=(rpm%10)+'0';
        stringrpm[4]='\0';
        
        can_transmit(RPM_MSG_ID,stringrpm,4);
        for(long delay=5000;delay--;);

       // can_receive(&message_id,data,&len);
    
       /* if(RPM_MSG_ID==message_id && len==4)
        {
            data[len]='\0';
          
            clcd_print((char*)data,LINE2(5));
        }*/
        key=edgetrigger();
        if(key==SWITCH1)
        {
            indicator=1; //right indication
          
        }
        else if(key==SWITCH2)
        {
            indicator=2;  //left indication//
          
        }
        else if(key==SWITCH3)
        {
            indicator=3;  //both sides indication
           
        }
        else if(key==SWITCH4)
        {
            indicator=4;  //for nil indication
        }
        can_transmit(INDICATOR_MSG_ID,&indicator,1);
        for(int delay=5000;delay--;);  
	}
}