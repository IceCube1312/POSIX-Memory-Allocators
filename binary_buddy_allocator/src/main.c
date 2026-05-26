#include "../include/buddy.h"
#include "../include/tests.h"

void main(int argc, char** argv){
	init_list();
	run_stress_test_allocating();
	testing();
	run_stress_test_fragmenting();
	run_stress_test_reallocating();
	run_stress_test_freeing();
	testing();
	printf("*NOTE* DEADDEAD Refers to free memory\n");
}
