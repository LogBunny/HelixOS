/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                          S C H E D U L E R                                */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* Scheduler implementation.                                                 */
/*****************************************************************************/

#include "thread/scheduler.h"
#include "machine/cpu.h"

extern CPU cpu;

void Scheduler::schedule(Entrant* item) {
	ready_queue.enqueue(item);
}

void Scheduler::remove(Entrant* item) {
	ready_queue.remove(item);
}

void Scheduler::yield() {
	Entrant* next = (Entrant*)ready_queue.dequeue();
	if (next) {
		Entrant* current = (Entrant*)active();
		if (current) {
			ready_queue.enqueue(current);
		}
		dispatch(*next);
	}
}

void Scheduler::exit() {
	Entrant* next = (Entrant*)ready_queue.dequeue();
	if (next) {
		dispatch(*next);
	} else {
		cpu.disable_int();
		while (true) {
			cpu.halt();
		}
	}
}

void Scheduler::kill(Entrant* item) {
	if (active() == item) {
		exit();
	} else {
		remove(item);
	}
}

void Scheduler::resume() {
	Entrant* next = (Entrant*)ready_queue.dequeue();
	if (next) {
		go(*next);
	}
}
