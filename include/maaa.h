#ifndef mem
#define mem

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/mman.h>

typedef struct node{
	size_t size;
	int MAGIC_BYTES;
	struct node* next; //24 byte properly aligned struct
	struct node* prev; //structs align their size to be divisble by their largest (8 here)
}NODE;

void testing();
void* maa_loc(size_t size);

#endif
