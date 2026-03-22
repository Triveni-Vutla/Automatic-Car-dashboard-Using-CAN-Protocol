/*
 * File:   ecu3main.c
 * Author: Triveni
 *
 * Created on 15 December, 2025, 3:41 PM
 */


#include <xc.h>
#include "clcd3.h"
#include "can3.h"
void main(void) 
{
    
    unsigned int  messageid;
    unsigned char data[8];
    unsigned int length=0;
    init_clcd();
    init_can() ;
     clcd_print("SPD|GEA|RPM |IND",LINE1(0));
         
    while(1)
    {
        
       
        can_receive(&messageid,data,&length);
        switch(messageid)
        {
            case SPEED_MSG_ID:
            {
                data[3]='\0';
                clcd_print(data,LINE2(0));
                break;
            }
            case GEAR_MSG_ID:
            {
                data[1]='\0';
                clcd_print(data,LINE2(5));
                break; 
            }
            case RPM_MSG_ID:
            {
                data[4]='\0';
                clcd_print(data,LINE2(8));
                break;
            }
            case INDICATOR_MSG_ID:
            {
                if(*data==1)
                {
                    clcd_print("->",LINE2(14));
                    PORTB=0XF0;
                }
                else if(*data==2)
                {
                    clcd_print("<-",LINE2(14)); 
                    PORTB=0X0F;
                }
                else if(*data==3)
                {
                    clcd_print("->",LINE2(14));
                    PORTB=0XF0;
                    for(long delay=50000;delay--;);
                    clcd_print("<-",LINE2(14));
                    PORTB=0X0F;
                    for(long delay=50000;delay--;);
                }
                
                else if(*data ==4)
                {
                    clcd_print("  ",LINE2(14));
                }
                break;
            }
        }
    }
}
