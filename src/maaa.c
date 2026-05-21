#include "../include/maaa.h"

void testing(){
	printf("Works\n");
	return;
}

void* maa_loc(size_t size){
	void* pointer;
	pointer=mmap(NULL,4096,PROT_EXEC|PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS);
	
	if(pointer==MAP_FAILED){ //mmap returns a void pointer
		fprintf(stderr,"Mmap Error :(\n");
		exit(-1);
	}

	NODE* freelisthead=pointer;
	freelisthead->size=
	
	printf("%p\n",pointer);
	return pointer;
}
