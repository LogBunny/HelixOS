/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                             C G A _ S C R E E N                           */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* This class allows accessing the PC's screen.  Accesses work directly on   */
/* the hardware level, i.e. via the video memory and the graphic adapter's   */
/* I/O ports.                                                                */
/*****************************************************************************/

#include "machine/cgascr.h"

/* Add your code here */

void CGA_Screen::show(int x, int y, char c, unsigned char attrib){
	int pos=(y*80+x)*2;
	video[pos]=c;
	video[pos+1]=attrib;
}

void CGA_Screen::setpos(int x,int y){
	// x and y define the cursor
	// TODO: maybe in the future have a seperate cursor class?
	this->x=x;
	this->y=y;
}

void CGA_Screen::getpos(int &x,int &y){
	x=this->x;
	y=this->y;
}

void CGA_Screen::print(char *text, int length, unsigned char attrib){
	
	for(int i=0;i<length;i++){
		show(this->x,this->y,text[i],attrib);
		this->x++;
		if(this->x>this->width){
			this->x=0;
			this->y++;
		}
	}
}
