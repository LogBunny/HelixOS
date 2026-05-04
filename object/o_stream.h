#ifndef __o_stream_include__
#define __o_stream_include__

#include "object/strbuf.h"

using Flags = unsigned int;

class O_Stream : public Stringbuffer
{
private:
    static constexpr Flags DEC = 0x01;
    static constexpr Flags HEX = 0x02;
    static constexpr Flags OCT = 0x04;
    static constexpr Flags BIN = 0x08;
    static constexpr Flags SHOWBASE = 0x10;

    Flags flags = DEC;

    int get_base() const;
    void set_base(Flags b);
    void write_unsigned(unsigned long long value, int base);

public:
    O_Stream() = default;

    virtual void flush()=0;

    void set_dec();
    void set_hex();
    void set_oct();
    void set_bin();

    Flags get_flags() const;

    O_Stream(const O_Stream&) = delete;
    O_Stream& operator=(const O_Stream&) = delete;

    // formatting operators
    O_Stream& operator<<(void* pointer);
    O_Stream& operator<<(unsigned char c);
    O_Stream& operator<<(char c);

    O_Stream& operator<<(unsigned short number);
    O_Stream& operator<<(short number);
    O_Stream& operator<<(unsigned int number);
    O_Stream& operator<<(int number);
    O_Stream& operator<<(unsigned long number);
    O_Stream& operator<<(long number);

    O_Stream& operator<<(const char* text);
    O_Stream& operator<<(O_Stream& (*fkt)(O_Stream&));
};
    /* manipulators */
    O_Stream& endl(O_Stream& os);
    O_Stream& dec(O_Stream& os);
    O_Stream& hex(O_Stream& os);
    O_Stream& oct(O_Stream& os);
    O_Stream& bin(O_Stream& os);

#endif
