#include "device/cgastr.h"
#include "machine/cgascr.h"
#include "machine/keyctrl.h"
#include "object/o_stream.h"

int main() {
  CGA_Screen screen;
  Keyboard_Controller keyboard;

  screen.print("                    ", 20, 0x07);

  CGA_Stream kout; // stream formatter

  kout << "PurrOS 2.0.0" << endl;
  kout << "Hello O_Stream!" << endl;
  kout << "Number: " << 42 << endl;
  kout << "Char test: " << 'A' << endl;

  kout << "Test          <stream result> -> <expected>" << endl;
  kout << "zero:         " << 0 << " -> 0" << endl;
  kout << "decimal:      " << dec << 42 << " -> 42" << endl;
  kout << "binary:       " << bin << 42 << dec << " -> 0b101010" << endl;
  kout << "octal:        " << oct << 42 << dec << " -> 052" << endl;
  kout << "hex:          " << hex << 42 << dec << " -> 0x2a" << endl;
  kout << "uint64_t max: " << ~((unsigned long)0) << " -> 18446744073709551615"
       << endl;
  kout << "int64_t max:  " << ~(1l << 63) << " -> 9223372036854775807" << endl;
  kout << "int64_t min:  " << (1l << 63) << " -> -9223372036854775808" << endl;
  kout << "some int64_t: " << (-1234567890123456789)
       << " -> -1234567890123456789" << endl;
  kout << "some int64_t: " << (1234567890123456789) << " -> 1234567890123456789"
       << endl;
  kout << "pointer:      " << reinterpret_cast<void *>(1994473406541717165ul)
       << " -> 0x1badcafefee1dead" << endl;
  kout << "smiley:       " << static_cast<char>(1) << endl;
  kout.flush();

  int speed = 0;
  int delay = 0;

  kout << "Use Arrow keys to control repeat rate:" << endl;
  kout << "UP/DOWN: Speed (0-31), LEFT/RIGHT: Delay (0-3)" << endl;
  kout.flush();

  while (true) {
    Key k = keyboard.key_hit();
    if (k.valid()) {
      bool changed = false;
      if (k.scancode() == Key::scan::up) {
        if (speed > 0)
          speed--;
        changed = true;
      } else if (k.scancode() == Key::scan::down) {
        if (speed < 31)
          speed++;
        changed = true;
      } else if (k.scancode() == Key::scan::left) {
        if (delay > 0)
          delay--;
        changed = true;
      } else if (k.scancode() == Key::scan::right) {
        if (delay < 3)
          delay++;
        changed = true;
      }

      if (changed) {
        keyboard.set_repeat_rate(speed, delay);
        kout << endl
             << "Repeat rate: Speed=" << speed << ", Delay=" << delay << endl;
      } else if (k.ascii() != 0) {
        kout << k.ascii();
      }
      kout.flush();
    }
  }

  return 0;
}
