#include "machine/cgascr.h"
#include "device/cgastr.h"
#include "object/o_stream.h"

int main()
{
    CGA_Screen screen;

    screen.print("                    ", 20, 0x07);

    CGA_Stream buf;        // buffer backend (flushes to screen)
    O_Stream out(&buf);    // stream formatter
    
    out << "PurrOS 2.0.0"<<endl;
    out << "Hello O_Stream!"<<endl;
    out << "Number: " << 42<<endl;
    out << "Char test: " << 'A'<<endl;
    buf.flush();
    return 0;
}
