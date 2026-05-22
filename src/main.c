#include "../include/maaa.h"

int main(int argc, char** argv){
	size_t *x=grow_heap(sizeof(size_t));
	*x=4;
	char* string=grow_heap(sizeof(char)*8);
	string[0]='5';
	string[1]='^';
	for(int i=0;i<2;i++){
		printf("%s\n",string[i]);
	}


	return 0;
}
