#include <at89c5131.h>
#include "LCD.h"

void main(){
unsigned char a;
unsigned char Correct[8]={"15A8*D6#"};
int j;
unsigned char Typed[8];

lcd_init();
lcd_cmd(0x80);													//Move cursor to first line
msdelay(4);
lcd_write_string("Enter Password: ");
lcd_cmd(0xC0);													//Move cursor to 2nd line of LCD
msdelay(4);


//we have to do it for 8 character
for(j=0;j<=7;j++){
	P3=0x0f;
  a=P3;                       // read the column
	a=a & 0x0f;                 // to ensure checking is done only on lower nibbles
	while (a!=0x0f){
	a=P3;
	a=a & 0x0f;
	}
	
	a=P3;
	a=a & 0x0f; 
	while (a == 0x0f){
	a=P3;
	a=a & 0x0f;
	}
	
	msdelay(20);           //debouncer for 20 msec
	a=P3;
	a=a & 0x0f;
	while (a == 0x0f){
	 a=P3;
	 a=a & 0x0f; 
	 while (a == 0x0f)
	   {a=P3;
	    a=a & 0x0f;}
	  msdelay(20);           //debouncer for 20 msec
	  a=P3;
	  a=a & 0x0f;
		}
	//checking for first row
	P3=0xff;
  P3 = P3 & 0xef;     // and with 11100000
	a=P3;
	a= a & 0x0f;
	if (a!=0x0f){               // any key from first row is pressed
			    if(a==0x0e){ Typed[j]='A';lcd_write_string("A");continue;}
					if(a==0x0d){ Typed[j]='3';lcd_write_string("3");continue;}
					if(a==0x0b){ Typed[j]='2';lcd_write_string("2");continue;}
					if(a==0x07){ Typed[j]='1';lcd_write_string("1");continue;}
			    }
	//checking 2nd row
	P3 = P3 & 0xdf;  //(when it comes from first row check P3=11101111)
	a=P3;
	a= a & 0x0f;
	if (a!=0x0f){              // any key from 2ND row is pressed
		      if(a==0x0e){ Typed[j]='B';lcd_write_string("B");continue;}
					if(a==0x0d){ Typed[j]='6';lcd_write_string("6");continue;}
					if(a==0x0b){ Typed[j]='5';lcd_write_string("5");continue;}
					if(a==0x07){ Typed[j]='4';lcd_write_string("4");continue;}
			    }
	//checking 3rd row
	P3 = P3 & 0xbf;  //(when it comes from 2nd row check P3=11001111)
	a=P3;
	a= a & 0x0f;
	if (a!=0x0f){              // any key from 3RD row is pressed
				 if(a==0x0e){ Typed[j]='C';lcd_write_string("C");continue;}
				 if(a==0x0d){ Typed[j]='9';lcd_write_string("9");continue;}
				 if(a==0x0b){ Typed[j]='8';lcd_write_string("8");continue;}
				 if(a==0x07){ Typed[j]='7';lcd_write_string("7");continue;}
				 }
  //checking 4th row
	P3 = P3 & 0x7f;  //(when it comes from 3rd row check P3=10001111)
	a=P3;
	a= a & 0x0f;
	if (a!=0x0f){              // any key from 4TH row is pressed
			   if(a==0x0e){ Typed[j]='D';lcd_write_string("D");continue;}
				 if(a==0x0d){ Typed[j]='#';lcd_write_string("#");continue;}
				 if(a==0x0b){ Typed[j]='0';lcd_write_string("0");continue;}
				 if(a==0x07){ Typed[j]='*';lcd_write_string("*");continue;}
	       }
}		
msdelay(1000);
//*** Typed and Correct both are the pointer if we do(Typed==Correct) it always false
// because the pointer to different blocks of memory can't be the same.WE have compare element wise
if (Typed[0]=='1'& Typed[1]=='5'& Typed[2]=='A'& Typed[3]=='8'& 
	Typed[4]=='*'& Typed[5]=='D'& Typed[6]=='6'& Typed[7]=='#'){
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("Correct Password");
	lcd_cmd(0xC0);													//Move cursor to 2nd line of LCD
	msdelay(4);
	lcd_write_string(" Access Granted ");
	while(1);
}
else{
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string(" Wrong Password ");
	lcd_cmd(0xC0);													//Move cursor to 2nd line of LCD
	msdelay(4);
	lcd_write_string(" Access Denied  ");
	while(1);
}
}
		
	
		
	