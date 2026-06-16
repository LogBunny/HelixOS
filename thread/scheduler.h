/*****************************************************************************/
/* Operating-System Construction                                             */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                          S C H E D U L E R                                */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/* Scheduler implementation.                                                 */
/*****************************************************************************/

#ifndef __schedule_include__
#define __schedule_include__

#include "thread/dispatch.h"
#include "object/queue.h"
#include "thread/entrant.h"

class Scheduler : public Dispatcher {
private:
	Queue ready_queue;
public:
	Scheduler (const Scheduler &copy) = delete; // prevent copying
	Scheduler& operator=(const Scheduler&) = delete; // prevent assignment

	Scheduler() {}

	void schedule(Entrant* item);
	void remove(Entrant* item);
	void yield();
	void exit();
	void kill(Entrant* item);
	void resume();
};

#endif
