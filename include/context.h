// Gives information about the kernel context

#ifndef kdebug_context_h
#define kdebug_context_h

#include "types.h"
#include "lowlevel.h"

// Represents an interrupt context
class Context {
	private:
		Context(pointer context);
	public:
		// The current context
		Context() { Context(interrupt_context); }
		~Context() { }

	private:
		pointer context;
};

#endif
