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

/* FUNCTIONS */
//#include "machine/keyctrl.h"
extern "C" void guardian (unsigned int slot);

/* GUARDIAN: Low-level interrupt handling. We will extend this function at */
/*           a later point in time.                                        */
//Keyboard_Controller keyboard;
void guardian (unsigned int slot)
{
//	if(slot == 33){
//		Key k = keyboard.key_hit();
  //      	if (k.valid()) {
    //        		kout << k.ascii();
      //      		kout.flush();
        //	}
	//}
}
