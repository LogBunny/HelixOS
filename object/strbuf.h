/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                       S T R I N G B U F F E R                             */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* The Stringbuffer class provides a buffer for collecting characters to be  */
/* printed to an output device, in our case the PC screen. The actual output */
/* occurs once the buffer is full, or when the user explicitly calls         */
/* flush().                                                                  */
/* As Stringbuffer is intended to be device independent, flush() is a        */
/* (pure) virtual method that must be defined by derived classes.            */
/*****************************************************************************/

#ifndef __strbuf_include__
#define __strbuf_include__

// The derived class must have flush() to print the buffer  and also
// reset pos to 0 after printing, Stringbuffer will not do that for us.
// Only handles assembling the buffer, not printing it. and size is hardcoded to
// 80 + 1 (for null char) because its just for old cga terminals which had 80
// columns.
class Stringbuffer {
protected:
  static const int SIZE = 80 + 1;
  char buffer[SIZE];
  int pos;

public:
  Stringbuffer();
  Stringbuffer(const Stringbuffer &copy) = delete;        // prevent copying
  Stringbuffer &operator=(const Stringbuffer &) = delete; // prevent assignment
  void put(char c);
  virtual void flush() = 0;
};

#endif
