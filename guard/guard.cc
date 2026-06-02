/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                                G U A R D                                  */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* Using this class, we can synchronize activities with a critical section   */
/* with interrupt handlers that also access this critical section. This      */
/* synchronization takes place along the prologue/epilogue model.            */
/*****************************************************************************/

/* Add your code here */

#include "guard.h"
#include "machine/cpu.h"
#include "gate.h"
extern CPU cpu;
void Guard::relay(Gate *item){
	//item->epilogue();
	if(avail()){
		enter();
		item->queued(false);
		cpu.enable_int();
		item->epilogue();
		leave();
	}else{
		if(!item->queued()){
			item->queued(true);
			cpu.disable_int();
			queue.enqueue(item);
			cpu.enable_int();
		}
	}
}

void Guard::leave(){
	retne();

	Gate *gate;
	//cpu.disable_int();
	while((gate = (Gate*)queue.dequeue())){
		gate->queued(false);
		cpu.enable_int();
		gate->epilogue();
		cpu.disable_int();
	}
}

Guard guard;
