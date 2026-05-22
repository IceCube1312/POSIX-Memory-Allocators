#include "../include/maaa.h"

int main(int argc, char** argv){
	size_t *x=real_malloc(sizeof(size_t));
	*x=4;
	char* string=real_malloc(sizeof(char)*8);
        string[0]='5';
	string[1]='^';
	string[2]='\0';
	printf("%s\n",string);
	printf("%i\n",*x);


	return 0;
}
