#include "alloc.h"

// This node represents a block in the free list (metadata + next node)
typedef struct node {
    void* addr;
    size_t size;
    int free;
    struct node* next;
} node;


// Create a pointer to the start of the allocated page by mmap


// Create a pointer to the head of the free list


/*
init_alloc()
- Use mmap to obtain a single 4KB page from the OS
- think about how the free list should look initially; one node may represent the entire page at the start
- failure cases would require to be addresssed 
*/
int init_alloc(){

    // obtain memory from OS

    // create initial free list node and set up its initial state

}


/*
cleanup()
- This function is used for releasing any memory acquired during initialization
- Consider what should happen if nothing was initialized
*/
int cleanup(){

}


/*
alloc(req_size)
- consider constraints on requested size (e.g., alignment)
- think about how to search the free list (e.g., first fit etc.)
- a larger block might be divided into two parts
- one part may be returned, the other remains free
*/
char *alloc(int req_size){

    // validate the request (should be non-zero and multiple of 8)

    // search through the free list

    // split the found suitable block

    // update allocation state
}


/*
dealloc(p)
- consider how to locate the block corresponding to p
- freeing may involve updating metadata
- adjacent free blocks might have to be combined
*/
void dealloc(char *p){

    // locate block in list and mark it free

    // merge with free neighbors if there are ones
}