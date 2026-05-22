#ifndef maaa
#define maaa

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/mman.h>

typedef struct node{
	size_t size;
	int MAGIC_BYTES;
	struct node* fd; //24 byte properly aligned struct
	struct node* bk; //structs align their size to be divisble by their largest (8 here)
}NODE;

void testing();
void* grow_heap(size_t size);
size_t calc_mem_req_size(size_t size, long page_size);
void attach_to_free_list(NODE* mem_head);

#endif
