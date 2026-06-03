/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                                  G A T E                                  */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* Class of objects that handle interrupts.                                  */
/*****************************************************************************/

#ifndef __Gate_include__
#define __Gate_include__
#include "object/chain.h"

/* Add your code here */ 
class Gate: public Chain{
	private:
		volatile bool in_queue;
	public:
		Gate() : in_queue(false) {}
		virtual bool prologue()=0;
		virtual void epilogue() {}
		void queued(bool q){
			in_queue = q;
		}
		bool queued(){
			return in_queue;
		}
};
#endif
