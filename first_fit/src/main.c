#include "../include/maaa.h"

int main(int argc, char** argv){
	testing();
	size_t *x=real_malloc(sizeof(size_t));
	*x=4;
	testing();
	char* string=real_malloc(sizeof(char)*8);
	testing();
        string[0]='5';
	string[1]='^';
	string[2]='\0';
	printf("%s\n",string);
	printf("%i\n",*x);
	real_free(x);
	testing();
	int* dead=real_malloc(sizeof(int)*10000);
	testing();
	real_free(string);
	testing();

	return 0;
}
