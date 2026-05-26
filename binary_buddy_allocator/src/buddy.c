#include "../include/buddy.h"

NODE* seg_list[NUM_BUCKET];
void* mem_base;
//seg_list[k] = free blocks of 2^(k+6)

void testing(){
	printf("Heap Seg List State-\n");
	NODE* temp=NULL;
	for(int i=0;i<NUM_BUCKET;i++){
		temp=seg_list[i];
		if(temp==NULL){
			printf("NULL ");
		}else{
			while(temp!=NULL){
				printf("%u ",temp->size);
				printf("%X ",temp->MAGIC_BYTES);
				temp=temp->fd;
			}
		}
		printf("\n");
	}
	printf("\n");
}

void init_list(){
	for(int i=0;i<NUM_BUCKET;i++){
		seg_list[i]=NULL;
	}
	seg_list[NUM_BUCKET-1]=mmap(NULL,MAX_SIZE,PROT_EXEC|PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_NORESERVE,-1,0); 
	
	//initializing 1 gigabyte of memory with the no reserve thingi which updates the page table of this mapping but only mapps the memory when we access it. Therefore we get less wastage of mem while having a big enough pool to allocate memory from.
	
	if(seg_list[NUM_BUCKET-1]==MAP_FAILED){
		fprintf(stderr,"ERR: MMAP DIDNT WORK :(\n");
		exit(-1);
	}
	
	NODE* header=seg_list[NUM_BUCKET-1];
	mem_base=header;
	
	header->fd=NULL;
	header->bk=NULL;
	header->size=MAX_SIZE-sizeof(NODE);
	header->MAGIC_BYTES=0xDEADDEAD;
}

//using __builtin_clz to get the leading zeros to calc the log of number in On time
int seg_list_index(size_t size){
	if(size>=MAX_SIZE){
		fprintf(stderr,"ERR: Nah mem too big fam cant do :(\n");
		return(-9);
	}

	size_t true_size=size+sizeof(NODE);
	int zero_before=__builtin_clzll(true_size-1); //true size -1 to account for perfect power of 2 cases
	int length=64-zero_before;
	int index=length-MIN_POWER_2;
	
	if(index<=0){
		return 0;
	}else{
		return index;
	}
}

NODE* pop_list(NODE** head){
	if((*head)==NULL){
		return NULL;
	}
	NODE* toreturn=(*head);
	(*head)=(*head)->fd;
	if((*head) != NULL){
		(*head)->bk=NULL;
	}
	toreturn->fd=NULL;
	toreturn->bk=NULL;
	return toreturn;
}

void attach_list(NODE **head, NODE* to_attach){
	to_attach->fd=(*head);
	if((*head)!=NULL) (*head)->bk=to_attach;
	(*head)=to_attach;
}

void detach_list(NODE**head ,NODE* to_be_detached){
	if(to_be_detached==NULL){
		fprintf(stderr,"ERR: Detaching NULL\n");
		exit(3);
	}
	if(to_be_detached==(*head)){
		(*head)=(*head)->fd;
	}
	
	if(to_be_detached->bk!=NULL) to_be_detached->bk->fd=to_be_detached->fd;
	if(to_be_detached->fd!=NULL) to_be_detached->fd->bk=to_be_detached->bk;
	
	to_be_detached->fd=NULL;
	to_be_detached->bk=NULL;
}


//indx is the number corresponding to the mem to be allcoated
//split indx is the smallest free mem block available which we are splitting to get mem into indx
void split_to_fill(int indx){
	if(seg_list[indx]!=NULL){
		return;
	}
	int split_indx=indx;
	//getting to the first available mem block in free list greater than the  required mem
	while(seg_list[split_indx]==NULL && split_indx<NUM_BUCKET-1){
		split_indx++;
	}
	if(seg_list[split_indx]==NULL){
		fprintf(stderr,"ERR: Out of memorry ???\n");
		exit(-9);
	}
	NODE* block1=NULL;
	NODE* block2=NULL;
	while(split_indx!=indx){
		//the size in the struct is EXCLUSIVE of the NODE size
		//splitting the block at split_indx and breaking it in powers of 2 till a block is allocated to indx
		block1=pop_list(&(seg_list[split_indx]));
		block2 = (NODE*)((char*)block1+((block1->size+sizeof(NODE))/2));
		block1->size=((block1->size+sizeof(NODE))/2)-sizeof(NODE);
	       	block2->size=block1->size;
		block2->fd=NULL;
		block2->bk=NULL;
		block2->MAGIC_BYTES=0xDEADDEAD;
		attach_list(&(seg_list[split_indx-1]),block1);
		attach_list(&(seg_list[split_indx-1]),block2);
		split_indx--;
	}
}

void* real_malloc(size_t size){
	int segindx=seg_list_index(size);
	if(segindx==-9){
		return NULL;
	}
	void* returnpointer=NULL;
	NODE* c_header=NULL;
	//if mem block exists for this size, returning the payload pointer to it
	if(seg_list[segindx]!=NULL){
	        c_header=pop_list(&(seg_list[segindx]));
		returnpointer=(NODE*)c_header+1;
	}else{
		split_to_fill(segindx);
		if(seg_list[segindx] ==NULL){
			fprintf(stderr,"ERR: Split didnt work :(\n");
			exit(-44);
		}
		c_header=pop_list(&(seg_list[segindx]));
		returnpointer=(NODE*)c_header+1;
	}
	c_header->MAGIC_BYTES=0x22222222;
	return returnpointer;
}

void coalesce_if_possible(int index){
	NODE* block=seg_list[index];

	if(block->size+sizeof(NODE)>=MAX_SIZE){
		return;
	}
	//subtracting meme base because the xor opertions only work when the memory is at 0 offset from 0.
	//We add the mem base offest again after the calc
	NODE* buddy=(NODE*)((char*)mem_base+ ((long unsigned int)((char*)block-(char*)mem_base) ^ (block->size + sizeof(NODE))));
	int indxA=seg_list_index(block->size);
	int indxB=seg_list_index(buddy->size);
	NODE* temp=NULL;
	while(block->size < ((size_t)1 << (MAX_POWER_2-1)) && buddy->MAGIC_BYTES==0xDEADDEAD && buddy->size==block->size){
		if(buddy < block){ //just so we can havE blok node at the start so we can add buddy to that
			temp = block;
			block = buddy;
			buddy = temp;
		}
		detach_list(&seg_list[indxA],block);
		detach_list(&seg_list[indxB],buddy);
		block->size=block->size+sizeof(NODE)+buddy->size;
		attach_list(&(seg_list[seg_list_index(block->size)]),block);
		if(block->size+sizeof(NODE)>=MAX_SIZE){
			break;
		}
		buddy=(NODE*)((char*)mem_base+ ((long unsigned int)((char*)block-(char*)mem_base) ^ (block->size + sizeof(NODE))));
	        indxA=seg_list_index(block->size);
	        indxB=seg_list_index(buddy->size);
	}
}


void real_free(void* free_this){
	NODE* head=(NODE*)free_this -1;
	if(head->MAGIC_BYTES==0xDEADDEAD){
		printf("MEM ALREADY FREE\n");
		return;
	}else if(head->MAGIC_BYTES!=0x22222222){
		fprintf(stderr,"ERR: Invalid Mem pointer passed\n");
		return;
	}
	head->MAGIC_BYTES=0xDEADDEAD;
	size_t size=head->size;
	int dx=seg_list_index(size);
	attach_list(&(seg_list[dx]),head);

        coalesce_if_possible(dx);
	return;
}
