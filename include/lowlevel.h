#ifndef kdebug_lowlevel_h
#define kdebug_lowlevel_h

#include "types.h"

// The position of the interrupt code in the current context
extern "C" pointer interrupt_context;

// The address of the multiboot data
extern "C" pointer mb_data;

// The address of the page directory
extern "C" pointer kernel_cr3;

#endif
