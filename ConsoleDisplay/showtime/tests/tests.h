#ifndef TESTS_H
#define TESTS_H

#include <stdio.h>

extern int failures;

#define CHECK(cond)                                                                                \
	do {                                                                                           \
		if (!(cond)) {                                                                             \
			printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                                 \
			failures++;                                                                            \
		}                                                                                          \
	} while (0)

void test_font(void);
void test_frame(void);
void test_text(void);
void test_layout(void);

#endif /* TESTS_H */
