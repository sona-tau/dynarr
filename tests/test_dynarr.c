#include <stdio.h>
#include "test.h"
#include "dynarr.h"

int main(void) {
	int*foo = da_new(int);

	for (int i = 1; i <= 10; ++i)
		da_append(foo, i);

	int counter = 1;
	for (size_t i = 0; i < da_length(foo); ++i) {
		ASSERT_EQ(foo[i], counter);
		counter += 1;
	}
	printf("test_dynarr: all tests passed\n");
	da_free(foo);
	return 0;
}
