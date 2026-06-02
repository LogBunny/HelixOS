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
	if(slot == 39){
       		 outb(0x20, 0x20);
        	return;
    	}

    	// Send EOI first, then re-enable interrupts
    	//if(slot >= 40)
        //	outb(0xa0, 0x20);
    	//outb(0x20, 0x20);

    	cpu.enable_int();
	//kout<< "IRQ: "<< slot << endl;
 	//cpu.enable_int();
//	plugbox.report(slot).prologue();
	Gate &gate = plugbox.report(slot);
	
	if(gate.prologue()){
		if(!gate.queued()){
			//gate.queued(true);
			guard.relay(&gate);
		}
	}
	// Manually send int complete
//	if (slot >= 40) {
         // Slave PIC: send EOI to both
  //       outb(0xa0, 0x20);
    //    }
      //  outb(0x20, 0x20);  // Master PIC EOI

}
