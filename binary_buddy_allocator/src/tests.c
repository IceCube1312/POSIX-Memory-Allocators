#include "../include/tests.h"

#define NUM_PTRS 5000
#define MAX_RANDOM_SIZE 1000000

void* allocated_ptrs[NUM_PTRS];

void run_stress_test_allocating(){
        printf("Initiating tests\n\n");
        srand(time(NULL));
        printf("Phase 1: Allocating %i random blocks...\n",NUM_PTRS);
        for(int i=0;i<NUM_PTRS;i++){
                size_t req_size=(rand()%MAX_RANDOM_SIZE)+1;
                allocated_ptrs[i]=real_malloc(req_size);
                
                if(allocated_ptrs[i]==NULL){
                        fprintf(stderr,"\nERR: Malloc no work at %i :(\n",i);
                        exit(-1);
                }
        }
        printf("Phase 1 Complete.\n\n");
}

void run_stress_test_fragmenting(){
	 printf("Phase 2: Freeing every EVEN index to fragment the heap...\n");
        for(int i=0;i<NUM_PTRS;i+=2){
                real_free(allocated_ptrs[i]);
                allocated_ptrs[i]=NULL; 
        }
        printf("Phase 2 Complete. Heap is fragmented.\n\n");
}

void run_stress_test_reallocating(){
        printf("Phase 3: Reallocating into the fragmented gaps...\n");
        for(int i=0;i<NUM_PTRS;i+=2){
                size_t req_size=(rand()%50000)+1; 
                allocated_ptrs[i]=real_malloc(req_size);
        }
        printf("Phase 3 Complete.\n\n");
}

void run_stress_test_freeing(){
        printf("Phase 4: Freeing all remaining blocks to trigger coalescing...\n");
        for(int i=0;i<NUM_PTRS;i++){
                if(allocated_ptrs[i]!=NULL){
                        real_free(allocated_ptrs[i]);
                }
        }
        printf("Phase 4 Complete.\n\n");
}
