/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                         C G A _ S T R E A M                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* The CGA_Stream class allows to print different data types as text strings */
/* to a PC's CGA screen.                                                     */
/* For attributes/colors and cursor positioning use the methods of class     */
/* CGA_Screen.                                                               */
/*****************************************************************************/


#include "device/cgastr.h"

void CGA_Stream::flush()
{
    // terminate buffer
    buffer[pos] = '\0';

    // print directly to CGA screen (fixed address)
    screen.print(buffer, pos, 0x07);
    
    // reset buffer
    pos = 0;


}
