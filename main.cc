#include "device/cgastr.h"
#include "machine/cpu.h"
#include "machine/pic.h"
#include "machine/plugbox.h"
#include "device/keyboard.h"
#include "user/appl.h"

extern CPU cpu;
extern PIC pic;
extern Plugbox plugbox;
extern Keyboard keyboard;
extern CGA_Stream kout;

int main() {
	kout.setpos(0, 0);
	kout << "PurrOS 2.0.0 - Task 2" << endl;
	kout.flush();

	// Initialize keyboard and interrupts
	keyboard.plugin();
	cpu.enable_int();

	Application app;
	app.action();

	return 0;
}
