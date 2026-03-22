#ifndef ECU1_H
#define ECU1_H
unsigned char edgetrigger(void);
#define ALLRELEASED 0X0F
#define LED1				RB0

#define ON				1
#define OFF				0
void init();

#define SWITCH1 0X0E
#define SWITCH2 0X0D
#define SWITCH3 0X0B
#define SWITCH4 0X07


#endif

