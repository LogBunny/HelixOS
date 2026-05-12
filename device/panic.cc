/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                                 P A N I C                                 */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* Default interrupt handler.                                                */
/*****************************************************************************/
/* Add your code here */ 
/* Add your code here */ 
#include "device/panic.h"
#include "machine/cpu.h"
#include "device/cgastr.h"

extern CPU cpu;

Panic panic;

void Panic::trigger(){
	// TODO: add print out for unexpected interrupt
	cpu.halt();	
}
