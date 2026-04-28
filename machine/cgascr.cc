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
#include "machine/io_port.h"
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
	
	int pos=y*80+x;
	this->port.outb(0x0f);
	this->data.outb(pos&0xff);
	this->port.outb(0x0e);
	this->data.outb((pos>>8)&0xff);
	
}

void CGA_Screen::getpos(int &x,int &y){
	x=this->x;
	y=this->y;
}

void CGA_Screen::print(char *text, int length, unsigned char attrib){
	
	for(int i=0;i<length;i++){
		char c=text[i];

		if(c=='\n'){
		  this->x=0;
		  this->y++;
		}else if(c=='\r'){
		  this->x=0; // Support for CRLF line endings
		}else{
		  show(this->x,this->y,text[i],attrib);
		  this->x++;
		}
		if(this->x>=this->width){
			this->x=0;
			this->y++;
		}

		if(this->y>=this->height){
			scroll();
			this->y=this->height - 1;
		}

		this->setpos(x,y);

	}
}

void CGA_Screen::scroll(){
	int row_size=this->width*2;

	for(int y=1;y<this->height;y++){
		for(int x=0;x<row_size; x++){
			video[(y-1)*row_size+x]=video[y*row_size+x];

		}
	}

	int last_row=(this->height - 1) * row_size;
	for(int x=0;x<this->width;x++){
		// clearing the last row after scroll
		video[last_row+x*2]=' ';
		video[last_row+x*2+1]=0x07;//default
	}
}
