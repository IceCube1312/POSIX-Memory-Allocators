#ifndef bbbuddy
#define bbbuddy

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <sys/types.h>
#include <stdint.h>
#include <math.h>
#include <sys/mman.h>

#define MIN_SIZE (1 << 6) //bytes for the header plus more
#define MAX_SIZE (1 << 30) //1 GIGABABY
#define NUM_BUCKET 25

typedef struct node{
	int size;
	int MAGIC_BYTES; //0xDEADDEAD for free and 0x22222222 for inuse
	struct node* fd;
	struct node* bk;
}NODE;

void testing();
void init_list();
int seg_list_index(size_t size);
void* real_malloc(size_t size);
void split_to_fill(int indx);
NODE* pop_list(NODE** head);
void detach_list(NODE** head, NODE* to_be_detached);
void attach_list(NODE** head, NODE* to_attach);
void real_free(void* free_this);
void coalesce_if_possible(int index);

#endif
