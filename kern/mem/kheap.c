#include "kheap.h"
#include <inc/memlayout.h>
#include <inc/dynamic_allocator.h>
#include <kern/conc/sleeplock.h>
#include <kern/proc/user_environment.h>
#include <kern/mem/memory_manager.h>
#include "../conc/kspinlock.h"

//==================================================================================//
//============================== GIVEN FUNCTIONS ===================================//
//==================================================================================//

//==============================================
// [1] INITIALIZE KERNEL HEAP:
//==============================================
//TODO: [PROJECT'25.GM#2] KERNEL HEAP - #0 kheap_init [GIVEN]
//Remember to initialize locks (if any)
struct empty_pages_info {
	LIST_ENTRY(empty_pages_info) prev_next_info;
	uint32 virtual_address;
};
LIST_HEAD(empty_pages_info_list, empty_pages_info);
struct empty_pages_info_list emptyPagesList;

struct empty_space_info {
	LIST_ENTRY(empty_space_info) prev_next_info;
	uint32 virtual_address;
	uint32 size;
};
LIST_HEAD(empty_space_info_list, empty_space_info);
struct empty_space_info_list emptySpacesList;

struct kspinlock heaplock;

void kheap_init()
{
	//==================================================================================
	//DON'T CHANGE THESE LINES==========================================================
	//==================================================================================
	{
		initialize_dynamic_allocator(KERNEL_HEAP_START, KERNEL_HEAP_START + DYN_ALLOC_MAX_SIZE);
		set_kheap_strategy(KHP_PLACE_CUSTOMFIT);
		kheapPageAllocStart = dynAllocEnd + PAGE_SIZE;
		kheapPageAllocBreak = kheapPageAllocStart;
		init_kspinlock(&heaplock, "heap_lock");
		LIST_INIT(&emptyPagesList);
		LIST_INIT(&emptySpacesList);
	}
	//==================================================================================
	//==================================================================================
}

//==============================================
// [2] GET A PAGE FROM THE KERNEL FOR DA:
//==============================================
int get_page(void* va)
{
	int ret = alloc_page(ptr_page_directory, ROUNDDOWN((uint32)va, PAGE_SIZE), PERM_WRITEABLE, 1);
	if (ret < 0)
		panic("get_page() in kern: failed to allocate page from the kernel");
	return 0;
}

//==============================================
// [3] RETURN A PAGE FROM THE DA TO KERNEL:
//==============================================
void return_page(void* va)
{
	unmap_frame(ptr_page_directory, ROUNDDOWN((uint32)va, PAGE_SIZE));
}


void page_mapping(uint32 va)
{
	struct FrameInfo *ptr_frame_info = NULL;
	int af = allocate_frame(&ptr_frame_info);
	if (af == 0) {
		int m = map_frame(ptr_page_directory, ptr_frame_info, va, 1);
	}
}


//==================================================================================//
//============================ REQUIRED FUNCTIONS ==================================//
//==================================================================================//
//===================================
// [1] ALLOCATE SPACE IN KERNEL HEAP:
//===================================
void* kmalloc(unsigned int size)
{
	//TODO: [PROJECT'25.GM#2] KERNEL HEAP - #1 kmalloc
	//Your code is here
	//Comment the following line
	//kpanic_into_prompt("kmalloc() is not implemented yet...!!");
	//TODO: [PROJECT'25.GM#2] KERNEL HEAP - #1 kmalloc
		//Your code is here
		//Comment the following line
		//kpanic_into_prompt("kmalloc() is not implemented yet...!!");

		if (size <= DYN_ALLOC_MIN_BLOCK_SIZE)
		{
			return alloc_block((uint32)size);
		}

		/* Allocating in empty pages and keeping track of remaining spaces */
		uint32 num_of_req_pages = ROUNDUP(size, PAGE_SIZE)/PAGE_SIZE;
		if (kheapPageAllocStart == kheapPageAllocBreak) {
			kheapPageAllocBreak = kheapPageAllocStart + ROUNDUP(size, PAGE_SIZE);
			for (uint32 i = 0; i < num_of_req_pages; ++i) {
				struct empty_pages_info* page = NULL;
				page->virtual_address = kheapPageAllocStart + i * PAGE_SIZE;
				page_mapping(page->virtual_address);
				LIST_INSERT_TAIL(&emptyPagesList, page);
			}
		}
		if (LIST_SIZE(&emptyPagesList) > 0 && LIST_SIZE(&emptyPagesList) >= num_of_req_pages) {
			acquire_kspinlock(&heaplock);
			uint32 virtual_address = LIST_FIRST(&emptyPagesList)->virtual_address;
			for (int i = 0; i < num_of_req_pages; ++i) {
				struct empty_pages_info* page = LIST_FIRST(&emptyPagesList);
				LIST_REMOVE(&emptyPagesList, page);
			}
			uint32 rem = ROUNDUP(size, PAGE_SIZE) - size;
			if (rem > 0) {
				struct empty_space_info* space = NULL;
				space->virtual_address = virtual_address + size;
				space->size = rem;
				page_mapping(space->size);
				LIST_INSERT_TAIL(&emptySpacesList, space);
			}
			release_kspinlock(&heaplock);
			return (void*)virtual_address;
		}

		else if (LIST_SIZE(&emptySpacesList) > 0) {
			/* Best fit */
			uint32 virtual_address;
			struct empty_space_info* space = NULL;
			LIST_FOREACH(space, &emptySpacesList) {
				if (space->size == size) {
					virtual_address = space->virtual_address;
					acquire_kspinlock(&heaplock);
					LIST_REMOVE(&emptySpacesList, space);
					release_kspinlock(&heaplock);
					return (void*)virtual_address;
				}
			}

			/* Worst fit */
			struct empty_space_info* worst_fit_space = NULL;
			uint32 mdiff = 0;	//remaining space
			LIST_FOREACH(space, &emptySpacesList) {
				if (space->size - size > mdiff) {
					mdiff = space->size - size;
					worst_fit_space = space;
				}
			}
			if (mdiff != 0) {
				virtual_address = worst_fit_space->virtual_address;
				struct empty_space_info* rem = NULL;
				rem->virtual_address = virtual_address + size;
				rem->size = mdiff;
				acquire_kspinlock(&heaplock);
				LIST_REMOVE(&emptySpacesList, worst_fit_space);
				LIST_INSERT_TAIL(&emptySpacesList, rem);
				release_kspinlock(&heaplock);
				return (void*)virtual_address;
			}

			/* Moving page alloc break if available */
			else if (kheapPageAllocBreak + ROUNDUP(size, PAGE_SIZE) <= KERNEL_HEAP_MAX) {
				uint32 alloc_size = ROUNDUP(size, PAGE_SIZE);
				virtual_address = kheapPageAllocBreak;
				acquire_kspinlock(&heaplock);
				kheapPageAllocBreak += alloc_size;
				uint32 rem = ROUNDUP(size, PAGE_SIZE) - size;
				if (rem > 0) {
					struct empty_space_info* space = NULL;
					space->virtual_address = virtual_address + size;
					space->size = rem;
					LIST_INSERT_TAIL(&emptySpacesList, space);
				}
				release_kspinlock(&heaplock);
				page_mapping(virtual_address);
				return (void*)virtual_address;
			}
		}

		/* None of the above is available */
		return NULL;
		//TODO: [PROJECT'25.BONUS#3] FAST PAGE ALLOCATOR

	//TODO: [PROJECT'25.BONUS#3] FAST PAGE ALLOCATOR
}

//=================================
// [2] FREE SPACE FROM KERNEL HEAP:
//=================================
void kfree(void* virtual_address)
{
	//TODO: [PROJECT'25.GM#2] KERNEL HEAP - #2 kfree
	//Your code is here
	//Comment the following line
	panic("kfree() is not implemented yet...!!");
}

//=================================
// [3] FIND VA OF GIVEN PA:
//=================================
unsigned int kheap_virtual_address(unsigned int physical_address)
{
	//TODO: [PROJECT'25.GM#2] KERNEL HEAP - #3 kheap_virtual_address
	//Your code is here
	//Comment the following line
	//panic("kheap_virtual_address() is not implemented yet...!!");
	unsigned int dir_index = physical_address & 0xFFC00000;
	unsigned int page_index = physical_address & 0x003FF000;
	unsigned int offset = physical_address & 0x000003FF;
	return PDX(dir_index) | PTX(page_index) | offset;

	/*EFFICIENT IMPLEMENTATION ~O(1) IS REQUIRED */
}

//=================================
// [4] FIND PA OF GIVEN VA:
//=================================
unsigned int kheap_physical_address(unsigned int virtual_address)
{
	//TODO: [PROJECT'25.GM#2] KERNEL HEAP - #4 kheap_physical_address
	//Your code is here
	//Comment the following line
	//panic("kheap_physical_address() is not implemented yet...!!");
	unsigned int *ptr = NULL;
	int ret = get_page_table(ptr_page_directory, virtual_address, &ptr);
	if (ret == TABLE_NOT_EXIST)
	{
		cprintf("Invalid address\n");
		return 0;
	}
	return PTX(ptr);
	/*EFFICIENT IMPLEMENTATION ~O(1) IS REQUIRED */
}

//=================================================================================//
//============================== BONUS FUNCTION ===================================//
//=================================================================================//
// krealloc():

//	Attempts to resize the allocated space at "virtual_address" to "new_size" bytes,
//	possibly moving it in the heap.
//	If successful, returns the new virtual_address, in which case the old virtual_address must no longer be accessed.
//	On failure, returns a null pointer, and the old virtual_address remains valid.

//	A call with virtual_address = null is equivalent to kmalloc().
//	A call with new_size = zero is equivalent to kfree().

extern __inline__ uint32 get_block_size(void *va);

void *krealloc(void *virtual_address, uint32 new_size)
{
	//TODO: [PROJECT'25.BONUS#2] KERNEL REALLOC - krealloc
	//Your code is here
	//Comment the following line
	panic("krealloc() is not implemented yet...!!");
}
