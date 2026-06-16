#include "device/cgastr.h"
#include "machine/cpu.h"
#include "machine/pic.h"
#include "machine/plugbox.h"
#include "device/keyboard.h"
#include "user/appl.h"
#include "thread/scheduler.h"

extern CPU cpu;
extern PIC pic;
extern Plugbox plugbox;
extern Keyboard keyboard;
extern CGA_Stream kout;

Scheduler scheduler;

int main() {
	kout.setpos(0, 0);
	kout.flush();

	// Initialize keyboard and interrupts
	keyboard.plugin();
	cpu.enable_int();

	Application app;
	scheduler.schedule(&app);
	scheduler.resume();

	return 0;
}
