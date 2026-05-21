#include "../include/maaa.h"

int main(int argc, char** argv){
	int *x=maa_loc(sizeof(int));
	*x=4;
	printf("%i\n%p\n",*x,x);q
	printf("sup\n");
	return 0;
}
