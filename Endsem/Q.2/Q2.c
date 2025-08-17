#include <at89c5131.h>
#include "lcd.h"


void main()
{ unsigned char arry1=["FPGAs available:"] ;
	unsigned char arry =["Xen10-8" ,"Arty-5" ,"De0-8", "Pynq-2"];
	unsigned char arry2=["Press I for Issue and R for Return"];
		transmit_char(arry1);
	  transmit_char(arry2);
	transmit_char(arry);
}