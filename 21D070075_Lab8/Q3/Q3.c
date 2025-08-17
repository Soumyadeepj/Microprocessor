#include <at89c5131.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "lcd.h"


sbit sw=P1^0;
sbit LED2=P3^7;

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
        str[len - (i + 1)] = rem + '0';  // we add rem to the ascii value to get corresponding  ascii value of rem
    }
    str[len] = '\0';                    //store null character to stop the character array.
	}

void display(unsigned char minute1[],unsigned char second1[],int min1,int sec1)
{ 
	lcd_cmd(0xC5);													
	msdelay(4);

	if(min1==0){
	lcd_write_string("00");}
	else if(min1<10){
		lcd_write_string("0");
		lcd_write_string(minute1);}
	else lcd_write_string(minute1);
		
	lcd_write_string(":");
		
	if(sec1==0){
	lcd_write_string("00");}
	else if(sec1<10){
		lcd_write_string("0");
		lcd_write_string(second1);}
	  else lcd_write_string(second1);

}
	
//Main function
void main(void){
unsigned char minute[2],second[2];
int time,high,low,min,sec;

//storing the values
P1=0xff;                                //initialise to take input
P3=0xff;	
lcd_init();
lcd_cmd(0x80);													//Move cursor to first line
msdelay(4);
lcd_write_string("   STOP-WATCH   ");
	
TMOD= 0x05;                              //counter 0 in mode one timer 1 in mode 1
TH0=0x00;
TL0=0x00;
	
//timer1
//TH1=0xBE;
//TL1=0xC4;
//ET1 = 1;
//EA = 1;                                  //activate global interrupts
//TR1 = 1;                                 //start timer 1
	
while(1){
if(sw==1)
  {TR0=1;                               //counter on
	high=(int)TH0;
	high=high*256;
	low=(int)TL0;
	time=high+low;
		
  if(time%60==0){
	   time=time/60;
	   min=time/60;
	   sec=time%60;
	   tostring(minute,min);
	   tostring(second,sec);
		
	   display(minute,second,min,sec);   //display time
	   }
  }
else{
	TR0=0;                              //counter off
	high=(int)TH0;
	high=high*256;
	low=(int)TL0;
	time=high+low;
  time=time/60;
	min=time/60;
	sec=time%60;
	
  tostring(minute,min);
	tostring(second,sec);
	
	display(minute,second,min,sec);
		
	}
}
}
	

