#include "device/cgastr.h"
#include "machine/cpu.h"
#include "machine/pic.h"
#include "machine/plugbox.h"
#include "device/keyboard.h"
#include "user/appl.h"
#include "user/loop.h"
#include "thread/scheduler.h"

extern CPU cpu;
extern PIC pic;
extern Plugbox plugbox;
extern Keyboard keyboard;
extern CGA_Stream kout;

Scheduler scheduler;

static char app_stack[4096];
Application app(&app_stack[4096]);

Loop loop1('A', 0, 20);
Loop loop2('B', 40, 20);

int main() {
	kout.setpos(0, 0);
	kout.flush();

	// Initialize keyboard and interrupts
	keyboard.plugin();
	cpu.enable_int();

	scheduler.ready(app);
	scheduler.ready(loop1);
	scheduler.ready(loop2);
	scheduler.resume();

	return 0;
}
