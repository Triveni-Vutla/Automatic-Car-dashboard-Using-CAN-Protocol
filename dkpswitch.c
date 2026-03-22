/*
 * File:   dkpswitch.c
 * Author: Triveni
 *
 * Created on 5 December, 2025, 4:27 PM
 */
#include<xc.h>
#include"ecu1head.h"
unsigned char edgetrigger(void)
{
    static  int i=1;
    if(((PORTC & 0X0F)!=ALLRELEASED)&&(i==1))
    {
        i=0;
        return PORTC & 0X0F;
    }
    else if(((PORTC & 0X0F)== ALLRELEASED))
    {
        i=1;
    }
    return  ALLRELEASED ;
}
