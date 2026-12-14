#include <stdio.h>

#include "tests.h"

int failures;

int main(void) {
	test_font();
	test_frame();
	test_text();
	test_layout();

	if (failures != 0) {
		printf("%d FAILURES\n", failures);
		return 1;
	}

	printf("all tests passed\n");
	return 0;
}
