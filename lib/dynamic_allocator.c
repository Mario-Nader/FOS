/*
 * dynamic_allocator.c
 *
 *  Created on: Sep 21, 2023
 *      Author: HP
 */
#include <inc/assert.h>
#include <inc/string.h>
#include "../inc/dynamic_allocator.h"
int32 blockAssign = 0;
uint16 case1 = 0,case2 = 0,case3 = 0,case4 = 0;
uint32 x = 80;
//==================================================================================//
//============================== GIVEN FUNCTIONS ===================================//
//==================================================================================//
//==================================
// [1] GET PAGE VA:
//==================================
//__inline__ uint32 to_page_va(struct PageInfoElement *ptrPageInfo)
//{
//	//Get start VA of the page from the corresponding Page Info pointer
//	int idxInPageInfoArr = (ptrPageInfo - pageBlockInfoArr);
//	return dynAllocStart + (idxInPageInfoArr << PGSHIFT);
//}



//==================================================================================//
//============================== HELPER FUNCTIONS ===================================//
//==================================================================================//

__inline__ uint32 to_page_va(struct PageInfoElement * ptrPageInfo)
{
    if (ptrPageInfo < &pageBlockInfoArr[0] || ptrPageInfo >= &pageBlockInfoArr[DYN_ALLOC_MAX_SIZE/PAGE_SIZE])
            panic("to_page_va called with invalid pageInfoPtr");
    //Get start VA of the page from the corresponding Page Info pointer
    int idxInPageInfoArr = (ptrPageInfo - pageBlockInfoArr);
    return dynAllocStart + (idxInPageInfoArr << PGSHIFT);
}

__inline__ struct PageInfoElement * to_page_info(uint32 va)
{
    int idxInPageInfoArr = (va - dynAllocStart) >> PGSHIFT;
    if (idxInPageInfoArr < 0 || idxInPageInfoArr >= DYN_ALLOC_MAX_SIZE/PAGE_SIZE)
        panic("to_page_info called with invalid pa");
    return &pageBlockInfoArr[idxInPageInfoArr];
}


__inline__ struct PageInfoElement* to_va_page(void* va)
{
    {
        assert((uint32)va >= dynAllocStart && (uint32)va < dynAllocEnd);
    }
    //Get page pointer in pageblockinfoarr from the corresponding start VA of the page

    int idxInPageInfoArr = ((uint32)va - dynAllocStart)>>PGSHIFT;
    struct PageInfoElement* page_ptr = &pageBlockInfoArr[idxInPageInfoArr];
    return page_ptr;

}

__inline__ void* va_to_pageva(void* va)
{
    {
        assert((uint32)va >= dynAllocStart && (uint32)va < dynAllocEnd);
    }
    // uint32 va_int = (uint32)va;
    // va_int = va_int & 0xFFFFF000;
    // void *va_ptr=(void*)va_int;
    // return va_ptr;
    //the AI code
    void *pVa = (void *) ((uint32)va & ~(PAGE_SIZE - 1));
    return pVa;
}


//==================================================================================//
//============================ REQUIRED FUNCTIONS ==================================//
//==================================================================================//

//==================================
// [1] INITIALIZE DYNAMIC ALLOCATOR:
//==================================
bool is_initialized = 0;
int32 initializations = 0;
int32 allocations = 0;
void initialize_dynamic_allocator(uint32 daStart, uint32 daEnd)
{
	// cprintf("the dynamic allocator is initialized for the time number %d \n",initializations++);
	//==================================================================================
	//DON'T CHANGE THESE LINES==========================================================
	//==================================================================================
	{
		assert(daEnd <= daStart + DYN_ALLOC_MAX_SIZE);
		is_initialized = 1;
	}
	//==================================================================================
	//==================================================================================
	//TODO: [PROJECT'25.GM#1] DYNAMIC ALLOCATOR - #1 initialize_dynamic_allocator
	//Your code is here
	dynAllocStart = daStart;
	dynAllocEnd = daEnd;
	LIST_INIT(&freePagesList);
	for(int i = 0 ; i < (daEnd - daStart)/PAGE_SIZE; i++){
		pageBlockInfoArr[i].block_size = 0;
		pageBlockInfoArr[i].num_of_free_blocks = 0;
//		pageBlockInfoArr[i].prev_next_info.le_next = NULL;
//		pageBlockInfoArr[i].prev_next_info.le_prev = NULL;
		LIST_INSERT_TAIL(&freePagesList,&pageBlockInfoArr[i]);
	}
	for(int i = 0 ; i < (LOG2_MAX_SIZE - LOG2_MIN_SIZE + 1); i++){
		LIST_INIT(&freeBlockLists[i]);
	}// the index of the freeBlockLists would be log2(sizeNeeded) - LOG2_MIN_SIZE

	//initialize array of page info  (done)
	//free page list 				 (done)
	//free block lists				 (done)

	//Comment the following line
//	panic("initialize_dynamic_allocator() Not implemented yet");

}


//===========================
// [2] GET BLOCK SIZE:
//===========================
__inline__ uint32 get_block_size(void *va)
{
	//TODO: [PROJECT'25.GM#1] DYNAMIC ALLOCATOR - #2 get_block_size
	//Your code is here
	// uint32 pageOffs = dynAllocStart & 0x00000FFF;
	uint32 pageVA = (uint32)va & 0xFFFFF000;
	struct PageInfoElement* page_pointer = to_va_page((void *)pageVA);
	return page_pointer->block_size;
	//Comment the following line
//	panic("get_block_size() Not implemented yet");
}



//===========================
// 3) ALLOCATE BLOCK:
//===========================
void *alloc_block(uint32 size)
{//size is given in bytes
	// if(case1 > x){
	// 	panic("%d case 1s out",x);
	// }
	allocations ++;
	//==================================================================================
	//DON'T CHANGE THESE LINES==========================================================
	//==================================================================================
	{
		assert(size <= DYN_ALLOC_MAX_BLOCK_SIZE);
	}

	//==================================================================================
	//==================================================================================
	//TODO: [PROJECT'25.GM#1] DYNAMIC ALLOCATOR - #3 alloc_block
	//Your code is here


	//rounding up the size of the allocated block to the nearest power of two
	uint32 temp = size;
	uint16 power = 3;
	while((1 << power) < size){
		power ++;
	}
	uint32 roundedSize = 1<<power;
	// cprintf("the rounded size for the allocation is calculated by %d with power equal to %d size is %d\n",roundedSize,power,size);





	if(freeBlockLists[power - LOG2_MIN_SIZE].size != 0){//case 1 if a free block from the same size exist
		// if(case1 > x){
		// 	panic("%d case 1s case 1.1",x);
		// }
		// cprintf("the first element of freeBlockLists[%d] when called in case 1 is %p \n",(power-LOG2_MIN_SIZE),(void*)LIST_FIRST(&freeBlockLists[power - LOG2_MIN_SIZE]));
//		panic("panic");
		// if(case1 == 0){// if the first time we enter case 1 print the whole list's next for verification
		// struct BlockElement * iterator;
		// iterator = freeBlockLists[power - LOG2_MIN_SIZE].lh_first;


		// for(int i = 0 ; i <freeBlockLists[power - LOG2_MIN_SIZE].size;i++){
		// 	cprintf("\nnext : %p ",(void*)iterator);
		// 	iterator = LIST_NEXT(iterator);
		// }
//		panic("read the list");
// }

		// if(case1 > x){
		// 	panic("%d case 1s case 1.2",x);
		// }

		// cprintf("this is the time number %d we enter case 1\n",++case1);
		// cprintf("the blockAssign value in the start of case 1 is %d\n", blockAssign);

		// if (case1 == 2){
		// 	panic("two case 1 and the allocations is %d and the initializations is %d", allocations,initializations);
		// }

		int idx = power - LOG2_MIN_SIZE;//calculating the index

		//validating the index
		if (idx < 0 || idx >= (LOG2_MAX_SIZE - LOG2_MIN_SIZE + 1)){
		    panic("alloc_block: invalid index %d \n", idx);
		}

		/* get first block safely */
		// cprintf("the first element in the freeBlockLists[%d] is %p when called in case 1\n",idx,(void*)LIST_FIRST(&freeBlockLists[idx]));

		//removing the allocated block from the freeBlockLists
		// if(case1 == 91){
		// 	panic("90 case 1s 1.1");
		// }
		struct BlockElement *blk = LIST_FIRST(&freeBlockLists[idx]);
		LIST_REMOVE(&freeBlockLists[idx], blk);
		//incrementing the number of assigned blocks
		blockAssign ++;

		// cprintf("the blk item is as follows : %p \n",blk);

		//validating the block pointer

		// if a block is null the number of assigned blocks is printed and a panic is raised
		if (!blk){
			// cprintf("the blk item is as follows : %p \n",blk);
			// cprintf("block Assigned for the %d time",blockAssign);
		    panic("alloc_block: expected block in freeBlockLists[%d] but list is empty the size of freeBlockLists[%d] is %d", idx,idx,freeBlockLists[idx].size);
		}


		/* find its page info and validate */
		// finding the VA of the page containing the block
		// if(case1 == 91){
		// 	panic("90 case 1s 1.2");
		// }
		void *pageVA = va_to_pageva((void*)blk);

		struct PageInfoElement *pageElement = to_page_info((uint32)pageVA);
		//assigning the page info pointer using the calculated VA
		// struct PageInfoElement *pageElement = to_va_page(pageVA);

		// if the pageElement is null a panic is raised
		if (!pageElement){
		    panic("alloc_block: block %p not inside dynamic allocator range (dynStart=%x dynEnd=%x)", blk, dynAllocStart, dynAllocEnd);
		}
		/* update bookkeeping */
		//validating the number of free blocks in the page
		if (pageElement->num_of_free_blocks == 0){
			panic("alloc_block: inconsistent num_of_free_blocks for page %p", pageVA);
		}

		//decreasing the number of free blocks in the page
		// if(case1 == 91){
		// 	panic("90 case 1s 1.3.1");
		// }
		pageElement->num_of_free_blocks--;
		// if(case1 == 91){
		// 	panic("90 case 1s 1.3.2");
		// }
		/* remove the element using the validated pointer */
		//printing the list before and after removal for verification
		// cprintf("before the list remove number %d the first element in the freeBlockLists[%d] is %p \n ",case1,idx,(void*)LIST_FIRST(&freeBlockLists[idx]));
		//printing the next of the block to be removed for verification
		// cprintf("the next is %p \n",(void*)LIST_NEXT(blk));
//		if(case1 == 1){
//			panic("case1 == 1");
//		}
		//removing the allocated block from the freeBlockLists
		// if(case1 == 91){
			// 	panic("90 case 1s 1.3.3");
			// }
		// if(freeBlockLists[idx].size > 2){
		// struct BlockElement * elem1 = LIST_NEXT(blk) ;
		// // cprintf("the elem1 is %p \n",(void*)elem1);
		// // cprintf("the elem1's next is %p \n",(void*)LIST_NEXT(elem1));
		// struct BlockElement * elem2 = LIST_NEXT(LIST_NEXT(blk)) ;
		// LIST_REMOVE(&freeBlockLists[idx], blk);
		// elem1->prev_next_info.le_next = elem2;
		// }else{
		// 	LIST_REMOVE(&freeBlockLists[idx], blk);
		// }

		// panic("panic");
		// LIST_REMOVE(&freeBlockLists[idx], blk);
		// cprintf("the next of the next is %p\n", LIST_NEXT(LIST_NEXT(blk)));

		// cprintf("after the list remove number %d the first element in the freeBlockLists[%d] is %p \n",case1,idx,(void*)LIST_FIRST(&freeBlockLists[idx]));
		// if(case1 == 91){
		// 	panic("90 case 1s 1.5");
		// }
		// if(case1  > x){
		// 	panic("%d case 1s  1.3", x);
		// }
		//returning the allocated block
		return blk;
		}




	else if(freePagesList.size != 0){//case 2 no free block from the same size exist but a free page exist
		//counting how many times we enter case 2
		// if(case1  > x){
		// 	panic("%d case 1s case 2", x);
		// }
		// cprintf("this is the time number %d we enter case 2",++case2);
		// cprintf("entering case 2 \n");
		// if (case2 == 6){
		// 	panic("panic case 2 == 6");
		// }


		//getting the va of the first free page
		// if(case1  > 60){
		// 	panic("60 case 1s case 2");
		// }
		struct PageInfoElement * pageInfoPtr = LIST_FIRST(&freePagesList);
		uint32 pVa = to_page_va(pageInfoPtr);

		// cprintf("the VA of the new allocated page is ");
		// cprintf(" %p \n",pVa);


		//panic("read the pointer");

		//allocating the page
		cprintf("allocating a new page at VA %p for blocks of size %d \n",(void *)pVa,roundedSize);
		get_page((void *) pVa);
		// panic("read the pva");


		//initializing the page Block size (roundedSize) and number of free blocks (PAGE_SIZE / roundedSize)
		pageInfoPtr->block_size = roundedSize;
		pageInfoPtr->num_of_free_blocks = PAGE_SIZE / roundedSize;




		//dividing the page into blocks and adding them to the corresponding freeBlockList
		for (uint32 i = 0 ; i < (PAGE_SIZE / roundedSize); i++){
			// void * blkVa = (void *)(pVa + (i * roundedSize));//calculating the VA of each block
			struct BlockElement * blk = (struct BlockElement *) (pVa + (i * roundedSize));//making a pointer of a BlockElement in the calculated VA
			//blk->prev_next_info.le_next = LIST_FIRST(&freeBlockLists[power - LOG2_MIN_SIZE]); //initializing the next pointer to the first element in this list
			LIST_INSERT_TAIL(&freeBlockLists[power - LOG2_MIN_SIZE], blk);//inseerting the block to the head of the corresponding freeBlockList
			// if(i <= 10 || i == (PAGE_SIZE / roundedSize)-1){//printing the first 10 blocks and the last one for verification
			// cprintf("block %d is allocated at address %p with the prev of %p \n",i,LIST_FIRST(&freeBlockLists[power - LOG2_MIN_SIZE]),(void *)LIST_PREV(blk));
			// }
		}

		//printing the first 10 elements in the list for verification
		// struct BlockElement * iterator;
		// iterator = freeBlockLists[power - LOG2_MIN_SIZE].lh_first;


		// for(int i = 0 ; i < freeBlockLists[power - LOG2_MIN_SIZE].size;i++){
		// 	cprintf("(%d) %p -> ",i,(void*)iterator);
		// 	iterator = LIST_NEXT(iterator);
		// }

		//printing the last 10 elements in the list for verification
		// cprintf("first verification");
		// iterator = freeBlockLists[power - LOG2_MIN_SIZE].lh_last;
		// if(case2 == 2){
		// 	panic("case2 == 2 1");
		// 	panic("panic");
		// }

		// for(int i = freeBlockLists[power - LOG2_MIN_SIZE].size ; i > 0;i--){
			// 	cprintf("(1 %d) %p <- ",case2,(void*)iterator);
			// 	iterator = LIST_PREV(iterator);
			// }

		// cprintf("\n case 2 is %d 1.1 ",case2);
		// panic("after first verification");
		//updating the freePagesList by decreasing the number of free pages and removing the first element (the allocated page)

		// cprintf("\n case 2 is %d and case 1 is %d 1.1.1 ",case2,case1);
		// cprintf("the first page in the freePagesList is %p \n",LIST_FIRST(&freePagesList));
		// cprintf("the first's next page in the freePagesList is %p and it's size is %d \n",LIST_NEXT(LIST_FIRST(&freePagesList)),freePagesList.size);
		// if (case2 == 2){
		// 	panic("panic");
		// }
		// struct PageInfoElement* pageElem1 = LIST_FIRST(&freePagesList);
		// struct PageInfoElement* pageElem2 = LIST_NEXT(LIST_FIRST(&freePagesList));

		// if (case2 == 2){
		// 	panic("panic before");
		// }

		// pageInfoPtr->num_of_free_blocks -= 1 ;
		// if(freePagesList.size > 2){
		// struct PageInfoElement* Page1 = LIST_FIRST(&freePagesList)->prev_next_info.le_next;
		// struct PageInfoElement* Page2 = LIST_FIRST(&freePagesList)->prev_next_info.le_next->prev_next_info.le_next;
		// LIST_REMOVE(&freePagesList,LIST_FIRST(&freePagesList));
		// Page1->prev_next_info.le_next = Page2;
		// }else{
		// 	LIST_REMOVE(&freePagesList,LIST_FIRST(&freePagesList));
		// }
		LIST_REMOVE(&freePagesList,pageInfoPtr);
		// cprintf("the first page in the freePagesList is %p \n",LIST_FIRST(&freePagesList));
		// cprintf("the first's next page in the freePagesList is %p and it's size is %d \n",LIST_NEXT(LIST_FIRST(&freePagesList)),freePagesList.size);
		// if (case2 == 6){
		// 	panic("panic after");
		// }
		uint32 idx = power - LOG2_MIN_SIZE;
		struct BlockElement *blk = LIST_FIRST(&freeBlockLists[idx]);
		LIST_REMOVE(&freeBlockLists[idx], blk);
		//incrementing the number of assigned blocks
		blockAssign ++;

		// cprintf("the blk item is as follows : %p \n",blk);

		//validating the block pointer

		// if a block is null the number of assigned blocks is printed and a panic is raised
		if (!blk){
			// cprintf("the blk item is as follows : %p \n",blk);
			// cprintf("block Assigned for the %d time",blockAssign);
		    panic("alloc_block: expected block in freeBlockLists[%d] but list is empty the size of freeBlockLists[%d] is %d", idx,idx,freeBlockLists[idx].size);
		}


		/* find its page info and validate */
		// finding the VA of the page containing the block
		// if(case1 == 91){
		// 	panic("90 case 1s 1.2");
		// }
		void *pageVA = va_to_pageva((void*)blk);

		struct PageInfoElement *pageElement = to_page_info((uint32)pageVA);
		//assigning the page info pointer using the calculated VA
		// struct PageInfoElement *pageElement = to_va_page(pageVA);

		// if the pageElement is null a panic is raised
		if (!pageElement){
		    panic("alloc_block: block %p not inside dynamic allocator range (dynStart=%x dynEnd=%x)", blk, dynAllocStart, dynAllocEnd);
		}
		/* update bookkeeping */
		//validating the number of free blocks in the page
		if (pageElement->num_of_free_blocks == 0){
			panic("alloc_block: inconsistent num_of_free_blocks for page %p", pageVA);
		}

		//decreasing the number of free blocks in the page
		// if(case1 == 91){
		// 	panic("90 case 1s 1.3.1");
		// }
		pageElement->num_of_free_blocks--;
		// if(case1 == 91){
		// 	panic("90 case 1s 1.3.2");
		// }
		/* remove the element using the validated pointer */
		//printing the list before and after removal for verification
		// cprintf("before the list remove number %d the first element in the freeBlockLists[%d] is %p \n ",case1,idx,(void*)LIST_FIRST(&freeBlockLists[idx]));
		//printing the next of the block to be removed for verification
		// cprintf("the next is %p \n",(void*)LIST_NEXT(blk));
//		if(case1 == 1){
//			panic("case1 == 1");
//		}
		//removing the allocated block from the freeBlockLists
		// if(case1 == 91){
			// 	panic("90 case 1s 1.3.3");
			// }
		// if(freeBlockLists[idx].size > 2){
		// struct BlockElement * elem1 = LIST_NEXT(blk) ;
		// // cprintf("the elem1 is %p \n",(void*)elem1);
		// // cprintf("the elem1's next is %p \n",(void*)LIST_NEXT(elem1));
		// struct BlockElement * elem2 = LIST_NEXT(LIST_NEXT(blk)) ;
		// LIST_REMOVE(&freeBlockLists[idx], blk);
		// elem1->prev_next_info.le_next = elem2;
		// }else{
		// 	LIST_REMOVE(&freeBlockLists[idx], blk);
		// }

		// panic("panic");
		// LIST_REMOVE(&freeBlockLists[idx], blk);
		// cprintf("the next of the next is %p\n", LIST_NEXT(LIST_NEXT(blk)));

		// cprintf("after the list remove number %d the first element in the freeBlockLists[%d] is %p \n",case1,idx,(void*)LIST_FIRST(&freeBlockLists[idx]));
		// if(case1 == 91){
		// 	panic("90 case 1s 1.5");
		// }
		// if(case1  > x){
		// 	panic("%d case 1s  1.3", x);
		// }
		//returning the allocated block


		// cprintf("\n case 2 is %d 1.2 ",case2);

		//initializing a void pointer to hold the allocated block(the first element in freeBlockLists[power - LOG2_MIN_SIZE]) to be returned


		// cprintf("\n case 2 is %d 1.3 ",case2);


		// cprintf("the allocated block is at the VA : ");
		// cprintf("%p \n",allocatedBlock);
		// cprintf("the first element of freeBlockLists[%d] when called in case 2 is %p \n",(power-LOG2_MIN_SIZE),(void*)LIST_FIRST(&freeBlockLists[power - LOG2_MIN_SIZE]));
		// cprintf("the first element's NEXT of freeBlockLists[%d] when called in case 2 is %p \n",(power-LOG2_MIN_SIZE),(void*)LIST_NEXT(LIST_FIRST(&freeBlockLists[power - LOG2_MIN_SIZE])));
		// cprintf("the first element's NEXT'S NEXT of freeBlockLists[%d] when called in case 2 is %p \n",(power-LOG2_MIN_SIZE),(void*)LIST_NEXT(LIST_NEXT(LIST_FIRST(&freeBlockLists[power - LOG2_MIN_SIZE]))));
		// cprintf("\n case 2 is %d 1.4 ",case2);

				//printing the first 10 elements in the list for verification
		// iterator = freeBlockLists[power - LOG2_MIN_SIZE].lh_first;

		// for(int i = 0 ; i < 10;i++){
		// 	cprintf("%p -> ",(void*)iterator);
		// 	iterator = LIST_NEXT(iterator);
		// }

		//printing the last 10 elements in the list for verification
		if(case2 == 2){
			// panic("case2 == 2 2.1");
		}
		// cprintf("\n case 2 is %d 2",case2);
		// iterator = freeBlockLists[power - LOG2_MIN_SIZE].lh_last;

		// for(int i = freeBlockLists[power - LOG2_MIN_SIZE].size ; i > 0;i--){
		// 	cprintf("(2) %p <- ",(void*)iterator);
		// 	iterator = LIST_PREV(iterator);
		// }

			if(case2 == 2){
			// panic("case2 == 2 2.2");
		}
		// panic("second verification done");
		// cprintf("the head's prev is %p \n",(void*)LIST_PREV(freeBlockLists[power - LOG2_MIN_SIZE].lh_first));
		// cprintf("the tail's next is %p \n",(void*)LIST_NEXT(freeBlockLists[power - LOG2_MIN_SIZE].lh_last));
		// panic("read the list before removal");
		// if(freeBlockLists[power - LOG2_MIN_SIZE].size > 2){
			// struct BlockElement * elem1 = freeBlockLists[power - LOG2_MIN_SIZE].lh_first->prev_next_info.le_next ;
			// struct BlockElement * elem2 = freeBlockLists[power - LOG2_MIN_SIZE].lh_first->prev_next_info.le_next->prev_next_info.le_next ;
		// LIST_REMOVE(&freeBlockLists[power - LOG2_MIN_SIZE],freeBlockLists[power - LOG2_MIN_SIZE].lh_first);
		// elem1->prev_next_info.le_next = elem2;
		// }else{
		// 	LIST_REMOVE(&freeBlockLists[power - LOG2_MIN_SIZE],freeBlockLists[power - LOG2_MIN_SIZE].lh_first);
		// }

		//removing the allocated block from the freeBlockLists
		// panic("panic after removal");
		// iterator = freeBlockLists[power - LOG2_MIN_SIZE].lh_first;
		// iterator = freeBlockLists[power - LOG2_MIN_SIZE].lh_first;
		// cprintf("\n");

		// for(int i = 0 ; i < freeBlockLists[power - LOG2_MIN_SIZE].size;i++){
			// 	cprintf("%p -> ",(void*)iterator);
			// 	iterator = LIST_NEXT(iterator);
			// }
			// cprintf("\n the itterator is now at %p \n",(void*)iterator);
		//printing the last 10 elements in the list for verification
		if(case2 == 2){
			// panic("case2 == 2 3");
		}
		// iterator = freeBlockLists[power - LOG2_MIN_SIZE].lh_last;
		// cprintf("\n the itterator is now at %p \n",(void*)iterator);
		// cprintf("\n the itterator prev is now at %p \n",(void*)iterator);
		// cprintf("third verification");
		// cprintf("\n case 2 is %d 3",case2);

		// for(int i = freeBlockLists[power - LOG2_MIN_SIZE].size ; i > 0;i--){
			// 	cprintf("(3) %p <- ",(void*)iterator);
		// 	iterator = LIST_PREV(iterator);
		// }


		// cprintf("\n the first element is  %p \n",(void*)freeBlockLists[power - LOG2_MIN_SIZE].lh_first);
		// panic("first third verification done");

		// panic("after third verification");
//		panic("read the list after removal");
// cprintf("the first element of freeBlockLists[%d] when called in case 2 2x is %p \n",(power-LOG2_MIN_SIZE),(void*)LIST_FIRST(&freeBlockLists[power - LOG2_MIN_SIZE]));
		// cprintf("the first element's next of freeBlockLists[%d] when called in case 2 is %p \n",(power-LOG2_MIN_SIZE),(void*)LIST_NEXT(LIST_FIRST(&freeBlockLists[power - LOG2_MIN_SIZE])));
		//		panic("panic");
		return blk;
	}



	else{ /*case 3 and 4 -> 3- there is no blocks of the specified size in the freeBlockLists a block of a higher size is allocated*/
		// panic("%d case 1s case 3&4",x);
		// panic("entered case three / four start");
		cprintf("there is no blocks of that size and the no free pages");
		uint32 newRoundedSize = roundedSize;
		uint8 exist = 0;
		while (power <= 11){
			if(freeBlockLists[power - LOG2_MIN_SIZE].size != 0){
				newRoundedSize = 1<<power;
				exist = 1;
				cprintf("nearest blocks found of size %d \n",newRoundedSize);
				break;
			}
			power ++;
		}
		if(exist == 1){

		int idx = power - LOG2_MIN_SIZE;//calculating the index
		//validating the index
		if (idx < 0 || idx >= (LOG2_MAX_SIZE - LOG2_MIN_SIZE + 1)){
		    panic("alloc_block: invalid index %d \n", idx);
		}
		struct BlockElement *blk = LIST_FIRST(&freeBlockLists[idx]);
		LIST_REMOVE(&freeBlockLists[idx], blk);
		//incrementing the number of assigned blocks
		blockAssign ++;
		// if a block is null the number of assigned blocks is printed and a panic is raised
		if (!blk){
		    panic("alloc_block: expected block in freeBlockLists[%d] but list is empty the size of freeBlockLists[%d] is %d", idx,idx,freeBlockLists[idx].size);
		}
		void *pageVA = va_to_pageva((void*)blk);
		struct PageInfoElement *pageElement = to_page_info((uint32)pageVA);
		// if the pageElement is null a panic is raised
		if (!pageElement){
		    panic("alloc_block: block %p not inside dynamic allocator range (dynStart=%x dynEnd=%x)", blk, dynAllocStart, dynAllocEnd);
		}
		/* update bookkeeping */
		//validating the number of free blocks in the page
		if (pageElement->num_of_free_blocks == 0){
			panic("alloc_block: inconsistent num_of_free_blocks for page %p", pageVA);
		}
		pageElement->num_of_free_blocks--;
		return (void*)blk;
		}else{
			cprintf("this is the time number %d we enter case 4",++case4);
			panic("there isn't enough memory in the dynamic allocator at the moment");
		}
	}

	//Comment the following line
//	panic("alloc_block() Not implemented yet");

	//TODO: [PROJECT'25.BONUS#1] DYNAMIC ALLOCATOR - block if no free block
}

//===========================
// [4] FREE BLOCK:
//===========================
void free_block(void *va)
{
	//==================================================================================
	//DON'T CHANGE THESE LINES==========================================================
	//==================================================================================
	{
		assert((uint32)va >= dynAllocStart && (uint32)va < dynAllocEnd);
	}
	//==================================================================================
	//==================================================================================

	//TODO: [PROJECT'25.GM#1] DYNAMIC ALLOCATOR - #4 free_block

	//not edge case complete
	//Your code is here
	uint32 va_int = (uint32)va;
	uint32 pageVA = va_int & 0xFFFFF000;
	struct PageInfoElement* page_ptr = to_va_page((void *)pageVA);
	uint32 blockSize = get_block_size(va);
	struct BlockElement *block = (struct BlockElement *)va;

	uint16 power = 3;
	while((1 << power) < blockSize){
		power ++;
	}
	uint32 roundedSize = 1<<power;
	if (roundedSize == blockSize)
		cprintf("block size = rounded size");

	uint32 idxInfreeBloockLists = power - LOG2_MIN_SIZE;

	freeBlockLists[idxInfreeBloockLists].size ++;

	LIST_INSERT_HEAD(&freeBlockLists[idxInfreeBloockLists] , block);
	page_ptr->num_of_free_blocks++;
	//adding to correct address in freeBlockLists



	if(page_ptr->block_size * page_ptr->num_of_free_blocks == PAGE_SIZE)
		{
			struct BlockElement *b , *nextB;
			//removal of all freed page's blocks from freeblocklists
			LIST_FOREACH(b , &(freeBlockLists[idxInfreeBloockLists]))
			{
				//check if block is inside page
				if ((uint32)b>=pageVA && (uint32)b<pageVA+PAGE_SIZE)
					LIST_REMOVE(&freeBlockLists[idxInfreeBloockLists],b);
//				b = LIST_PREV(nextB);
			}
			//free page
			page_ptr->block_size = 0;
			page_ptr->num_of_free_blocks = 0;
			LIST_INSERT_HEAD(&freePagesList , page_ptr);



			//free frame
			return_page(&pageVA);
		}
	//Comment the following line
//	panic("free_block() Not implemented yet");
}

//==================================================================================//
//============================== BONUS FUNCTIONS ===================================//
//==================================================================================//

//===========================
// [1] REALLOCATE BLOCK:
//===========================
void *realloc_block(void* va, uint32 new_size)
{
	//TODO: [PROJECT'25.BONUS#2] KERNEL REALLOC - realloc_block
	//Your code is here
	//Comment the following line
	panic("realloc_block() Not implemented yet");
}



