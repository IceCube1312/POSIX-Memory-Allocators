#include "../include/maaa.h"

long page_size=0;
NODE* freelisthead=NULL; //initialing stuff as 0 and NULL because global varibales should be constant at compile time

void testing(){
	printf("---------\n");
	NODE* temp=freelisthead;
	while(temp!=NULL){
		fprintf(stdout,"size : %i\nMagicBytes: %X\n",temp->size,temp->MAGIC_BYTES);
		temp=temp->fd;
	}
	return;
}

size_t calc_mem_req_size(size_t size,long page_size){
	size=size+sizeof(NODE);
	size_t mem = (size/page_size)+1;
	if(size % page_size ==0){
		mem--;
	}
	mem=mem*page_size;
	return mem;
}

void attach_to_free_list(NODE* mem_head){
	if(freelisthead==NULL){
		freelisthead=mem_head;
	}else{
		NODE* temp=freelisthead;
		NODE* prev=NULL;
		while(temp!=NULL && temp<mem_head){
			prev=temp;
			temp=temp->fd;
		}
		//now inseting new node between prev and temp
		if(prev==NULL){//insertion at the start
			mem_head->fd=temp;
			temp->bk=mem_head;
			freelisthead=mem_head;
		}else if(temp==NULL){ //insertion at the end
			prev->fd=mem_head;
			mem_head->bk=prev;
		}else{
			mem_head->fd=temp;
			temp->bk=mem_head;
			mem_head->bk=prev;
			prev->fd=mem_head;
		}
	}
}


void grow_heap(size_t size){
	page_size=sysconf(_SC_PAGESIZE);

	size_t mem_size=calc_mem_req_size(size,page_size);

	void* pointer;
	pointer=mmap(NULL,mem_size,PROT_EXEC|PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
	
	if(pointer==MAP_FAILED){ //mmap returns a void pointer, can be compared directly with integer value
		fprintf(stderr,"ERR: Mmap Error :(\n");
		exit(-1);
	}

	NODE* mem_head=pointer;
	mem_head->size=mem_size-sizeof(NODE);
	mem_head->MAGIC_BYTES=0xDEADDEAD;
	mem_head->fd=NULL;
	mem_head->bk=NULL;
	printf("%p\n",mem_head);


	attach_to_free_list(mem_head);

}

//Splitting logic and things: 
//1. We split the acquired free mem block from the free list only if it's size is larger than requested_memory +sizeof(NODE) because we want the free list entry to be able to hold a header too.
//2. If it's size is smaller than or equal to requested_memory + sizeof(NODE) , we just allocate the entire thing to the process and let it worry about internal fragmentation.
//Note -  here we are talking about the free block size which is exclusize of its own header.

NODE*  find_free_mem_block(size_t size){
	NODE* temp=freelisthead;
	while(temp!=NULL && temp->size < size){
		temp=temp->fd;
	}
	if(temp==NULL){
		return NULL;
	}else{
		return temp;
	}
}

NODE* splitting_node(NODE* free_block,size_t size){ //takes the entire allocated node, spilts and returns the part which is t be treturned
	if(free_block->size <= (size + sizeof(NODE))){
		fprintf(stderr,"ERR: Split no split :(\n");
		exit(-3);
	}
	size_t return_block_size = size+sizeof(NODE);

	free_block->size=free_block->size-return_block_size;

	NODE* return_node = (NODE*)((char*)free_block+ sizeof(NODE) + free_block->size); //using char* so it does pointer arithmetic one at a time, like ptr+1 will give you ptr+1*sizeof(the pointer data type).

	return_node->fd=NULL;
	return_node->bk=NULL;
	return_node->size=size;
	return_node->MAGIC_BYTES=0x22222222;
	return return_node;
}

NODE* detach(NODE* free_block){
	NODE* bk=free_block->bk;
	NODE* fd=free_block->fd;
	if(bk!=NULL){
	       	bk->fd=fd;
	}else{
		freelisthead=free_block->fd;
	}
	if(fd!=NULL) fd->bk=bk;
	free_block->bk=NULL;
	free_block->fd=NULL;
	free_block->MAGIC_BYTES=0x22222222;
	return free_block;
}

void* real_malloc(size_t size){
	NODE* free_mem=find_free_mem_block(size);
	if(free_mem==NULL){
		grow_heap(size);
		free_mem=find_free_mem_block(size);
	}
	if(free_mem==NULL){
		fprintf(stderr,"ERR: No Memory :(\n");
		exit(-2);
	}
	NODE* return_block=NULL;
	if(free_mem->size > size+sizeof(NODE)){
		return_block=splitting_node(free_mem,size);
	}else{
		return_block=detach(free_mem);
	}
	void* return_pointer=(NODE*)return_block+1;
	return return_pointer;
}

void coalesce(NODE* header){
	NODE* node_to_coalesce=NULL;
	if(header->bk!=NULL && (void*)((char*)header->bk+sizeof(NODE)+header->bk->size) ==(void*)header){
		header->bk->size+=sizeof(NODE)+header->size;
		header->bk->fd=header->fd;
		if(header->fd!=NULL) header->fd->bk=header->bk;
		header=header->bk;
	}
	if(header->fd!=NULL && (void*)((char*)header+header->size+sizeof(NODE)) == (void*)header->fd){
		header->size+=sizeof(NODE)+header->fd->size;
		NODE* fd=header->fd;
		header->fd=header->fd->fd;
		if(header->fd !=NULL) header->fd->bk=header;
	}
}

void real_free(void* pointer){
	if(pointer==NULL){
		fprintf(stderr,"ERR: Freeing NULL :(");
		exit(-4);
	}
	NODE* header= (NODE*)pointer-1;
	if(header->MAGIC_BYTES == 0xDEADDEAD){
		fprintf(stderr,"ERR: Already Mem Free:(\n");
		exit(67);
	}else if(header->MAGIC_BYTES !=0x22222222){
		fprintf(stderr,"ERR: Invalid Pointer :(\n");
		exit(99);
	}
	header->MAGIC_BYTES=0xDEADDEAD;
	attach_to_free_list(header);
	coalesce(header);
}
