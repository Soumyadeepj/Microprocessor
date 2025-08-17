#include <at89c5131.h>
#include "lcd.h"
#include <stdio.h>
void main()
{unsigned char input_array[5]; // array for 8bit
 unsigned char temp,value;
 int i,j,k,check;
 
	lcd_init();
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);                                 // define input port of P1
	lcd_write_string(" START PROGRAM  ");
	msdelay(5000);
	
	P1=0x0F;
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("  FIRST INPUT   ");
	msdelay(5000);
	
  P1=P1 & 0x0f;
	input_array[0]= P1;                      // STORE FIRST INPUT
	value=P1;
  value = value<<4;                      // left shift to blink LED
	value= value|0x0f;	                   // so that it can take input
	P1=value;                             //p1=xxxx1111 display first input
	
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("   NEXT INPUT1   ");
	msdelay(5000);
	
	P1=P1 & 0x0f;  
  input_array[1]= P1;         //0000yyyy	
  value = P1;
  value = value<<4;                      // left shift to blink LED
	value= value|0x0f;	                   // so that it can take input

	//pause for 1 second
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("                ");
	msdelay(1000);
	
	P1=value ;                     //p1=yyyy1111  display 2nd input
	
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("   NEXT INPUT2   ");
	msdelay(5000);
	
	P1=P1 & 0x0f;  
  input_array[2]= P1;         //0000yyyy	   
	value = P1;
  value = value<<4;                      // left shift to blink LED
	value= value|0x0f;	                   // so that it can take input
	
	//pause for 1 second
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("                ");
	msdelay(1000);
	
	P1=value ;                     //p1=yyyy1111  display 3rd input
	
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("   NEXT INPUT3   ");
	msdelay(5000);
	
   P1=P1 & 0x0f;  
	input_array[3]= P1;         //0000yyyy	
	value = P1;
	value = value<<4;                      // left shift to blink LED
	value= value|0x0f;	                   // so that it can take input
	
	//pause for 1 sec
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("            ");
	msdelay(1000);
	
	P1=value ;                     //p1=yyyy1111  display 4th input
	
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("   NEXT INPUT4   ");
	msdelay(5000);
	
	P1=P1 & 0x0f;  
  input_array[4]= P1;         //0000yyyy	
  value = P1;
	value = value<<4;                      // left shift to blink LED
	value= value|0x0f;	                   // so that it can take input
	
	//pause for 1 sec
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("                ");
	msdelay(1000);
	
	P1=value ;                     //p1=yyyy1111  display 5th input

	//sorting
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("   SORTING...   ");
	msdelay(5000);
	
	P1=0x0F ; // ALL LED OFF
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("   SORTING      ");
	lcd_cmd(0xC0);													//Move cursor to 2nd line of LCD
	msdelay(4);
	lcd_write_string("   COMPLETED    ");
	msdelay(1000);
	
	// sorting in ascending order
   for ( i = 0; i < 4; i++)
    {// Last i elements are already in place
        for ( j = 0; j < 4-i; j++)
        {
            if (input_array[j] > input_array[j+1])
            {// Swap arr[j] and arr[j+1]
                temp = input_array[j];
                input_array[j] = input_array[j+1];
                input_array[j+1] = temp;
            }
        }
    }

		for ( k=0; k<5;k++)
	   {P1=input_array[k]<<4;       //0000YYYY TO YYYY0000
	   msdelay(5000);
	   P1=0x0f;
	   msdelay(1000);
		 }
	P1=0xff ;//turns all led for 5 sec
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("  NUMBER TO BE  ");
	lcd_cmd(0xC0);													//Move cursor to 2nd line of LCD
	msdelay(4);
	lcd_write_string("    SEARCHED    ");
	msdelay(5000) ;                      // during this give the number to be searched :

	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("                ");
	lcd_cmd(0xC0);													//Move cursor to 2nd line of LCD
	msdelay(4);
	lcd_write_string("                ");	 
	P1=P1&0x0f;                       //0000xxxx
	msdelay(1000);
		 
	if (input_array[0]== P1)
			 {	check=0;
				 P1=0x10;}
	else if (input_array[1]== P1)
			 {	check=0;
				 P1=0x20;}
	else if (input_array[2]== P1)
			 {check=0;
				 P1=0x30;}
	else if (input_array[3]== P1)
			 {check=0;
				 P1=0x40;}
	else if (input_array[4]== P1)
			 {check=0;	
				 P1=0x50;}
	else  {check=1;
		 P1=0x0f;}
if (check==0){
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("   THE INDEX    ");
	lcd_cmd(0xC0);													//Move cursor to 2nd line of LCD
	msdelay(4);
	lcd_write_string("       IS       ");	
  } 
else{
	lcd_cmd(0x80);													//Move cursor to first line
	msdelay(4);
	lcd_write_string("     NUMBER       ");
	lcd_cmd(0xC0);													//Move cursor to 2nd line of LCD
	msdelay(4);
	lcd_write_string("    NOT FOUND     ");	
	} 
while(1);
	 }