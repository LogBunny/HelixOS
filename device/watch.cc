/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              W A T C H                                    */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* Handles timer interrupts by managing a time slice and triggering a        */
/* process switch if necessary.                                              */
/*****************************************************************************/

/* Add your code here */ 
/* Add your code here */ 
 
/* Add your code here */ 
/* Add your code here */ 
#include "watch.h"
#include "machine/plugbox.h"
#include "machine/pic.h"
#include "syscall/guarded_scheduler.h"

extern Plugbox plugbox;
extern PIC pic;
extern Guarded_Scheduler scheduler;

void Watch::windup()
{
    plugbox.assign(Plugbox::timer, *this);
    pic.allow(PIC::timer);
}

bool Watch::prologue()
{
    return true;
}

void Watch::epilogue()
{
    scheduler.resume();
}
