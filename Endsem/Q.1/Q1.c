#include <at89c5131.h>
#include "lcd.h"
#include <stdio.h>
sbit LED2=P3^6;

void timer1_isr () interrupt 3
{
   LED2 = ~LED2;
	 TH1=0xFF;
	 TL1=0xFE;
   //Reload values for TH1 and TL1. Start timer 1.
   
}


void tostring(char str[], int num)
{ int i, rem, len = 0, n;
    n = num;
    while (n != 0)
    {   len++;
        n /= 10;
    }
    for (i = 0; i < len; i++)
    {   rem = num % 10;
        num = num / 10;
        str[len - (i + 1)] = rem + '\0';  // we add rem to the ascii value to get corresponding  ascii value of rem
    }
    str[len] = '\0';                    //store null character to stop the character array.
	}


 
void main(){
	unsigned long int  p,q,p1,p0,q1,q0,r0,r1,r2,r;
	unsigned long char prod1[9];
	unsigned long char Time[5];
	unsigned long int time,high,low;
	//Algorithm designed by Elizabeth:
	//timer 0
	TMOD= 0x15;                              //counter 0 in mode one timer 1 in mode 1
  TH0=0x00;
  TL0=0x00;
	TR0=1;
	
	TH1=0xFF;
	TL1=0xFE;
	ET1 = 1;
	EA = 1;  //activate global interrupts
	TR1 = 1; //start timer 1

	
	p=9653;
	q=43801;
	p1= p/10;
	p0=p%10;
	q1=q/10;
	q0=q%10;
	r0=p0*q0;
	r1=(p0+p1)*(q0+q1);
	r2=p1*q1;
	r= r0 + (r1 - r0 - r2)*10 + r2*100;
	
	TR0=0;
	high=(int)TH0;
	high=high*256;
	low=(int)TL0;
	time=high+low;
	
	tostring(Time,time);
	
	tostring(prod1,r);
	
	lcd_init();
	lcd_cmd(0x81);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("Prod1=");
	lcd_write_string(prod1);
	
	
	lcd_cmd(0xC0);													//Move cursor to 2nd line of LCD
	msdelay(4);
	lcd_write_string("Time1=");
	lcd_write_string(Time);
	lcd_write_string("us");
	while(1);
}
	
	
	
	
