// Read/write from/to kernel memory

#ifndef kdebug_memory_h
#define kdebug_memory_h

#include "types.h"
#include "pager.h"
#include <string>

using namespace std;

// Represents an address space
class Memory {
	private:
		Memory(pointer cr3) : cr3(cr3) { }
	public:
		// The current address space
		Memory() { Memory(kernel_cr3); }

		// Returns how much data was copied
		size_t copyFromContext(pointer source, void * dest, size_t size);
		size_t copyToContext(void * source, pointer dest, size_t size);

		// Get a string from this context
		string readString(pointer source);

		// The page size used
		const pointer pageSize = 4096;
	private:
		pointer cr3;
};


#endif
