#include "alloc.h"

// Node for free list
typedef struct node {
    void* addr;
    size_t size;
    int free;
    struct node* next;
} node;

// Global variables
static void* memory_start = NULL;
static node* head = NULL;

/*
init_alloc()
*/
int init_alloc(){
    // Allocate 4KB page
    memory_start = mmap(NULL, PAGESIZE, PROT_READ | PROT_WRITE, 
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if(memory_start == MAP_FAILED)
        return 1;

    // Create initial free node
    head = (node*) malloc(sizeof(node));
    if(head == NULL)
        return 1;

    head->addr = memory_start;
    head->size = PAGESIZE;
    head->free = 1;
    head->next = NULL;

    return 0;
}

/*
cleanup()
*/
int cleanup(){
    if(memory_start == NULL)
        return 1;

    // Free linked list
    node* temp = head;
    while(temp){
        node* next = temp->next;
        free(temp);
        temp = next;
    }

    // Return memory to OS
    if(munmap(memory_start, PAGESIZE) == -1)
        return 1;

    memory_start = NULL;
    head = NULL;

    return 0;
}

/*
alloc(req_size)
*/
char *alloc(int req_size){

    // Validate size
    if(req_size <= 0 || req_size % MINALLOC != 0)
        return NULL;

    node* curr = head;

    // First-fit search
    while(curr){
        if(curr->free && curr->size >= req_size){

            // Split if larger
            if(curr->size > req_size){
                node* new_node = (node*) malloc(sizeof(node));
                if(new_node == NULL)
                    return NULL;

                new_node->addr = (char*)curr->addr + req_size;
                new_node->size = curr->size - req_size;
                new_node->free = 1;
                new_node->next = curr->next;

                curr->next = new_node;
                curr->size = req_size;
            }

            curr->free = 0;
            return (char*) curr->addr;
        }

        curr = curr->next;
    }

    return NULL; // no suitable block
}

/*
dealloc(p)
*/
void dealloc(char *p){

    if(p == NULL)
        return;

    node* curr = head;

    // Find node
    while(curr){
        if(curr->addr == p){
            curr->free = 1;
            break;
        }
        curr = curr->next;
    }

    // Merge adjacent free blocks
    curr = head;
    while(curr && curr->next){
        if(curr->free && curr->next->free){
            node* temp = curr->next;

            curr->size += temp->size;
            curr->next = temp->next;

            free(temp);
        } else {
            curr = curr->next;
        }
    }
}