// Some functions for saving and restoring the kernel screen

#ifndef kdebug_screen_h
#define kdebug_screen_h

namespace Screen {
	void Save(); // Save the current screen in a buffer
	void Flip(); // Swap the two screens around (to show what was on the 
				 // screen before the debugger took over)
};

#endif
