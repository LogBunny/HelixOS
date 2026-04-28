/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                            O _ S T R E A M                                */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* The O_Stream class defines the << operator for several pre-defined data   */
/* types and thereby realizes output functionality similar to C++'s iostream */
/* library. By default, this class supports printing characters, strings and */
/* integer numbers of various bit sizes. Another << operator allows to use   */
/* so-called 'manipulators'.                                                 */
/*                                                                           */
/* Besides class O_Stream this file also defines the manipulators hex, dec,  */
/* oct and bin for choosing the basis in number representations, and endl    */
/* for implementing an (implicitly flushing) line termination.               */
/*****************************************************************************/

#include "o_stream.h"

void O_Stream::set_base(Flags b) {
    flags &= ~(DEC | HEX | OCT | BIN); // clear all base flags
    flags |= b;                        // set new base
}

int O_Stream::get_base() const {
    if (flags & HEX) return 16;
    if (flags & OCT) return 8;
    if (flags & BIN) return 2;
    return 10;
}

void O_Stream::flush() {
    buf->flush();
}


void O_Stream::set_dec() {
    set_base(DEC);
}

void O_Stream::set_hex() {
    set_base(HEX);
}

void O_Stream::set_oct() {
    set_base(OCT);
}

void O_Stream::set_bin() {
    set_base(BIN);
}


void O_Stream::write_unsigned_base(unsigned long long value) {
    char tmp[64];
    int i = 0;

    const char* digits = "0123456789ABCDEF";

    if (value == 0) {
        buf->put('0');
        return;
    }

    while (value > 0) {
        int base = get_base();
        tmp[i++] = digits[value % base];
        value /= base;
    }

    while (i--) {
        buf->put(tmp[i]);
    }
}

O_Stream& O_Stream::operator<<(void* pointer) {
    unsigned long long addr = (unsigned long long)pointer;

    buf->put('0');
    buf->put('x');

    write_unsigned_base_override(addr, 16);

    return *this;
}

void O_Stream::write_unsigned_base_override(unsigned long long value, int base_override) {
    char tmp[64];
    int i = 0;

    const char* digits = "0123456789ABCDEF";

    if (value == 0) {
        buf->put('0');
        return;
    }

    while (value > 0) {
        tmp[i++] = digits[value % base_override];
        value /= base_override;
    }

    while (i--) {
        buf->put(tmp[i]);
    }
}

O_Stream& O_Stream::operator<<(unsigned char c){
    buf->put(c);
    return *this;
};

O_Stream& O_Stream::operator<<(char c){
    buf->put(c);
    return *this;
};

O_Stream& O_Stream::operator<<(unsigned short number) {
    write_unsigned_base(number);
    return *this;
};

O_Stream& O_Stream::operator<<(short number) {
    if (number < 0) {
        buf->put('-');
        write_unsigned_base((unsigned long long)(-number));
    } else {
        write_unsigned_base((unsigned long long)number);
    }
    return *this;
};


O_Stream& O_Stream::operator<<(unsigned int number) {
    write_unsigned_base(number);
    return *this;
};


O_Stream& O_Stream::operator<<(int number) {
    if (number < 0) {
        buf->put('-');
        write_unsigned_base((unsigned long long)(-number));
    } else {
        write_unsigned_base((unsigned long long)number);
    }
    return *this;
};

O_Stream& O_Stream::operator<<(unsigned long number) {
    write_unsigned_base(number);
    return *this;
}

O_Stream& O_Stream::operator<<(long number) {
    if (number < 0) {
        buf->put('-');
        write_unsigned_base((unsigned long long)(-number));
    } else {
        write_unsigned_base((unsigned long long)number);
    }
    return *this;
};

O_Stream& O_Stream::operator<<(char* text) {
    if (!text) return *this;

    while (*text) {
        buf->put(*text++);
    }
    return *this;
}

O_Stream& O_Stream::operator<<(O_Stream& (*fkt)(O_Stream&)) {
    return fkt(*this);
}

O_Stream& endl(O_Stream& os) {
    os << '\n';
    os.flush();
    return os;
}

O_Stream& hex(O_Stream& os) {
    os<< "0x";
    os.set_hex();
    return os;
}

O_Stream& dec(O_Stream& os) {
    os.set_dec();
    return os;
}

O_Stream& oct(O_Stream& os) {
    os<<"0";
    os.set_oct();
    return os;
}

O_Stream& bin(O_Stream& os) {
    os<<"0b";
    os.set_bin();
    return os;
}
