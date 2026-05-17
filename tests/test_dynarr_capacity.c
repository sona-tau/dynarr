#include <stdio.h>
#include "test.h"
#include "dynarr.h"

static void test_initial_state(void) {
	int *arr = da_new(int);
	ASSERT_EQ(da_length(arr), (size_t)0);
	ASSERT_EQ(da_capacity(arr), (size_t)0);
	da_free(arr);
}

static void test_first_append_sets_capacity_to_8(void) {
	int *arr = da_new(int);
	da_append(arr, 1);
	ASSERT_EQ(da_capacity(arr), (size_t)8);
	da_free(arr);
}

static void test_growth_from_8_to_12(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 8; i++)
		da_append(arr, i);
	ASSERT_EQ(da_capacity(arr), (size_t)8);
	da_append(arr, 8);  /* 9th element triggers growth: 8 + 8/2 = 12 */
	ASSERT_EQ(da_capacity(arr), (size_t)12);
	da_free(arr);
}

static void test_growth_from_12_to_18(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 12; i++)
		da_append(arr, i);
	ASSERT_EQ(da_capacity(arr), (size_t)12);
	da_append(arr, 12);  /* 13th element triggers growth: 12 + 12/2 = 18 */
	ASSERT_EQ(da_capacity(arr), (size_t)18);
	da_free(arr);
}

static void test_reserve_sets_capacity(void) {
	int *arr = da_new(int);
	da_reserve(arr, 100);
	ASSERT_EQ(da_capacity(arr), (size_t)100);
	ASSERT_EQ(da_length(arr), (size_t)0);
	da_free(arr);
}

static void test_reserve_is_noop_when_smaller(void) {
	int *arr = da_new(int);
	da_reserve(arr, 50);
	da_reserve(arr, 20);  /* must not shrink */
	ASSERT_EQ(da_capacity(arr), (size_t)50);
	da_free(arr);
}

static void test_reserve_preserves_elements(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 5; i++)
		da_append(arr, i);
	da_reserve(arr, 100);
	ASSERT_EQ(da_length(arr), (size_t)5);
	for (size_t i = 0; i < 5; i++)
		ASSERT_EQ(arr[i], (int)i);
	da_free(arr);
}

static void test_reserve_prevents_realloc_during_fill(void) {
	int *arr = da_new(int);
	da_reserve(arr, 20);
	for (int i = 0; i < 20; i++)
		da_append(arr, i);
	/* capacity must still be exactly 20 — no growth was triggered */
	ASSERT_EQ(da_capacity(arr), (size_t)20);
	ASSERT_EQ(da_length(arr), (size_t)20);
	da_free(arr);
}

int main(void) {
	test_initial_state();
	test_first_append_sets_capacity_to_8();
	test_growth_from_8_to_12();
	test_growth_from_12_to_18();
	test_reserve_sets_capacity();
	test_reserve_is_noop_when_smaller();
	test_reserve_preserves_elements();
	test_reserve_prevents_realloc_during_fill();
	printf("test_dynarr_capacity: all tests passed\n");
	return 0;
}
