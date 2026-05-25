#include "../include/buddy.h"

void main(int argc, char** argv){
	init_list();
	testing();
	int* x=real_malloc(sizeof(int));
	*x=6;
	testing();
	char* y=real_malloc(sizeof(char)*667);
	testing();
	real_free(x);
	testing();
	printf("%i\n",seg_list_index(41));
}
