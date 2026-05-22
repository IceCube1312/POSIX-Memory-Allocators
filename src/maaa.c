#include "../include/maaa.h"

long page_size=0;
NODE* freelisthead=NULL; //initialing stuff as 0 and NULL because global varibales should be constant at compile time

void testing(){
	printf("Works\n");
	return;
}

size_t calc_mem_req_size(size_t size,long page_size){
	size_t mem = (size/page_size)+1;
	mem=mem*page_size;
	return mem;
}

void attach_to_free_list(NODE* mem_head){
	if(freelisthead=NULL){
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


void* grow_heap(size_t size){
	page_size=sysconf(_SC_PAGESIZE);

	size_t mem_size=calc_mem_req_size(size,page_size);

	void* pointer;
	pointer=mmap(NULL,mem_size,PROT_EXEC|PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
	
	if(pointer==MAP_FAILED){ //mmap returns a void pointer, can be compared directly with integer value
		fprintf(stderr,"Mmap Error :(\n");
		exit(-1);
	}

	NODE* mem_head=pointer;
	mem_head->size=mem_size-sizeof(NODE);
	mem_head->MAGIC_BYTES=1;
	mem_head->fd=NULL;
	mem_head->bk=NULL;

	attach_to_free_list(mem_head);

	void* pointer_after_head=(NODE*)pointer+1;
	return pointer_after_head;
}
