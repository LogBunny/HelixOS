/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              G U A R D I A N                              */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* The system's central interrupt handling routine.                          */
/* The parameter specifies the number of the interrupt that occurred.        */
/*****************************************************************************/

/* INCLUDES */
#include "machine/plugbox.h"
#include "machine/cpu.h"
#include "guard.h"
#include "device/cgastr.h"
#include "machine/io_port.h"
/* FUNCTIONS */

extern "C" void guardian (unsigned int slot);

/* GUARDIAN: Low-level interrupt handling. We will extend this function at */
/*           a later point in time.                                        */
extern Plugbox plugbox; // singleton
extern CPU cpu;
void guardian (unsigned int slot)
{
	// Spurious IRQ from master (slot 39) or slave (slot 47):
	// In auto-EOI mode no manual EOI needed, just return.
	if(slot == 39 || slot == 47){
		outb(0x20, 0x20);
		return;
	}

	 if(slot >= 40)
        	outb(0xa0, 0x20);
    	outb(0x20, 0x20);

	// Re-enable interrupts to allow higher-priority nesting
	cpu.enable_int();

	Gate &gate = plugbox.report(slot);

	if(gate.prologue()){
		// relay() handles the queued-check atomically under cli
		guard.relay(&gate);
	}
}
