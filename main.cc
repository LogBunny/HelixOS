/* Add your code here */ 

#include "machine/cgascr.h"

int main()
{
/* Add your code here */ 
 CGA_Screen screen;

 screen.show(0,1,'P',(unsigned char)0x07);
 screen.show(1,1,'u',(unsigned char)0x07);
 screen.show(2,1,'r',(unsigned char)0x07);
 screen.show(3,1,'r',(unsigned char)0x07);
 screen.show(4,1,' ',(unsigned char)0x07);
 screen.show(5,1,'O',(unsigned char)0x07);
 screen.show(6,1,'S',(unsigned char)0x07);
/* Add your code here */ 
 
/* Add your code here */ 
 
	return 0;
}
