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

#ifndef __cgastr_include__
#define __cgastr_include__

#include "object/strbuf.h"
#include "machine/cgascr.h"

class CGA_Stream : public Stringbuffer
{
private:
    CGA_Screen screen;

public:
    CGA_Stream() = default;

    CGA_Stream(const CGA_Stream &copy) = delete;
    CGA_Stream& operator=(const CGA_Stream&) = delete;

    void flush() override;
};

#endif
