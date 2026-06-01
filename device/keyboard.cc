/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                            K E Y B O A R D                                */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* Keyboard driver.                                                          */
/*****************************************************************************/

#include "device/keyboard.h"
#include "machine/plugbox.h"
#include "machine/pic.h"
#include "device/cgastr.h"

Keyboard keyboard;

void Keyboard::plugin() {
	plugbox.assign(Plugbox::keyboard, *this);
	pic.allow(PIC::keyboard);
}

bool Keyboard::prologue() {
	Key k = key_hit();
	if (k.valid()) {
		if (k.ctrl() && k.alt() && k.scancode() == Key::scan::del) {
			reboot();
		} //else if (k.ascii() != 0) {
		//	kout << k.ascii();
		//	kout.flush();
		//}
	}
	return true;
}

void Keyboard::epilogue(){
	Key k = key_hit();
	if(k.ascii()){
		kout << k.ascii();
		kout.flush();
	}
}
