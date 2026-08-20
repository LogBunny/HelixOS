/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                            K E Y B O A R D                                */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* Keyboard driver.                                                          */
/*****************************************************************************/

#ifndef __Keyboard_include__
#define __Keyboard_include__

#include "machine/keyctrl.h"
#include "guard/gate.h"
#include "machine/key.h"
 
class Keyboard : public Gate, public Keyboard_Controller
{
private:
	Key k;
public:
	Keyboard(const Keyboard &copy) = delete; // prevent copying
	Keyboard& operator=(const Keyboard&) = delete; // prevent assignment
	Keyboard() {}

	// PLUGIN: "Plugs in" the keyboard (driver). From now on, keypresses are handled.
	void plugin();

	// PROLOGUE: To start the interrupt handling routine.
	bool prologue() override;

	void epilogue() override;
};

extern Keyboard keyboard;

#endif
