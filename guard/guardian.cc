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
/* FUNCTIONS */

extern "C" void guardian (unsigned int slot);

/* GUARDIAN: Low-level interrupt handling. We will extend this function at */
/*           a later point in time.                                        */
extern Plugbox plugbox; // singleton
extern CPU cpu;
void guardian (unsigned int slot)
{
	kout<< "IRQ: "<< slot << endl;
 	cpu.enable_int();
//	plugbox.report(slot).prologue();
	Gate &gate = plugbox.report(slot);
	
	if(gate.prologue()){
		if(!gate.queued()){
			gate.queued(true);
			guard.relay(&gate);
		}
	}



}
