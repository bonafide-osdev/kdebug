// This class implements paging lookup.

#include "types.h"
#include <map>

class Pager {
	public:
		Pager(pointer cr3) : cr3(cr3) { }
		void * lookup(pointer virtual);
	
	private:
		pointer cr3;
		std::map<pointer, void *> cache;
};
