#include "machine/pic.h"

PIC pic;

PIC::PIC() : master_mask(0x21), slave_mask(0xa1) {
}

void PIC::allow(int interrupt_device) {
	if (interrupt_device < 8) {
		unsigned char mask = master_mask.inb();
		mask &= ~(1 << interrupt_device);
		master_mask.outb(mask);
	} else {
		unsigned char mask = slave_mask.inb();
		mask &= ~(1 << (interrupt_device - 8));
		slave_mask.outb(mask);
	}
}

void PIC::forbid(int interrupt_device) {
	if (interrupt_device < 8) {
		unsigned char mask = master_mask.inb();
		mask |= (1 << interrupt_device);
		master_mask.outb(mask);
	} else {
		unsigned char mask = slave_mask.inb();
		mask |= (1 << (interrupt_device - 8));
		slave_mask.outb(mask);
	}
}

bool PIC::is_masked(int interrupt_device) {
	if (interrupt_device < 8) {
		return (master_mask.inb() & (1 << interrupt_device)) != 0;
	} else {
		return (slave_mask.inb() & (1 << (interrupt_device - 8))) != 0;
	}
}
