// Functions to help linking with some of the libraries

// Fake locks, for dlmalloc
// KDebug is single threaded so doesn't need locking
#include "locks.h"
#include "os.h"

void grab_lock(lock * l) { (void)l; }
void release_lock(lock * l) { (void)l; }

// virt_alloc and virt_free, also for dlmalloc
// These need more effort than the locks above :-)

#define VM_PAGE_COUNT 1024 // 4MB of RAM, a lot :-)
#define PAGE_SIZE 4096

static char memory[PAGE_SIZE * VM_PAGE_COUNT];
static char * mem_array; // Aligned to 4KB

// I can't be bothered to use bitfields
static bool is_used[VM_PAGE_COUNT];

void * virt_alloc(size_t size) {
	// First of all see if we need to set up mem_array
	if (!mem_array) {
		mem_array = memory;
		mem_array = (char *)((pointer)mem_array - (pointer)mem_array % PAGE_SIZE + PAGE_SIZE);
	}

	// mem_array loses up to a page to alignment, so the last page is never used
	size_t pages = (size + PAGE_SIZE - 1) / PAGE_SIZE;
	size_t i = 0;
	size_t remaining = pages;

	while (i + remaining <= VM_PAGE_COUNT - 1 && remaining > 0) {
		if (is_used[i])
			remaining = pages;
		else
			remaining --;

		i++;
	}

	if (pages == 0 || remaining != 0)
		// Not enough memory here
		return 0;

	// We found one, but i is immediately after it
	for (size_t j = i - pages; j < i; j++)
		is_used[j] = true;
	return &mem_array[(i - pages) * PAGE_SIZE];
}

void virt_free(void * p, size_t size) {
	pointer index = ((pointer)p - (pointer)mem_array) / PAGE_SIZE;

	for (size_t i = 0; i * PAGE_SIZE < size; i++)
		is_used[index + i] = false;
}
