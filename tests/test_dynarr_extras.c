#include <stdio.h>
#include "test.h"
#include "dynarr.h"

/* --- da_clear / da_is_empty --- */

static void test_clear_resets_length(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 5; i++)
		da_append(arr, i);
	da_clear(arr);
	ASSERT_EQ(da_length(arr), (size_t)0);
	da_free(arr);
}

static void test_clear_preserves_capacity(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 8; i++)
		da_append(arr, i);
	size_t cap = da_capacity(arr);
	da_clear(arr);
	ASSERT_EQ(da_capacity(arr), cap);
	da_free(arr);
}

static void test_can_append_after_clear(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 5; i++)
		da_append(arr, i);
	da_clear(arr);
	da_append(arr, 99);
	ASSERT_EQ(da_length(arr), (size_t)1);
	ASSERT_EQ(arr[0], 99);
	da_free(arr);
}

static void test_is_empty_on_new_array(void) {
	int *arr = da_new(int);
	ASSERT(da_empty(arr));
	da_free(arr);
}

static void test_is_empty_false_after_append(void) {
	int *arr = da_new(int);
	da_append(arr, 1);
	ASSERT(!da_empty(arr));
	da_free(arr);
}

static void test_is_empty_true_after_clear(void) {
	int *arr = da_new(int);
	da_append(arr, 1);
	da_clear(arr);
	ASSERT(da_empty(arr));
	da_free(arr);
}

/* --- da_swap_remove --- */

static void test_swap_remove_middle(void) {
	int *arr = da_new(int);
	/* [0,1,2,3,4] -> remove index 2 -> [0,1,4,3] */
	for (int i = 0; i < 5; i++)
		da_append(arr, i);
	da_swap_remove(arr, 2);
	ASSERT_EQ(da_length(arr), (size_t)4);
	ASSERT_EQ(arr[0], 0);
	ASSERT_EQ(arr[1], 1);
	ASSERT_EQ(arr[2], 4);
	ASSERT_EQ(arr[3], 3);
	da_free(arr);
}

static void test_swap_remove_first(void) {
	int *arr = da_new(int);
	/* [0,1,2,3] -> remove index 0 -> [3,1,2] */
	for (int i = 0; i < 4; i++)
		da_append(arr, i);
	da_swap_remove(arr, 0);
	ASSERT_EQ(da_length(arr), (size_t)3);
	ASSERT_EQ(arr[0], 3);
	ASSERT_EQ(arr[1], 1);
	ASSERT_EQ(arr[2], 2);
	da_free(arr);
}

static void test_swap_remove_last(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 3; i++)
		da_append(arr, i);
	da_swap_remove(arr, 2);  /* same as pop when removing last */
	ASSERT_EQ(da_length(arr), (size_t)2);
	ASSERT_EQ(arr[0], 0);
	ASSERT_EQ(arr[1], 1);
	da_free(arr);
}

static void test_swap_remove_only_element(void) {
	int *arr = da_new(int);
	da_append(arr, 42);
	da_swap_remove(arr, 0);
	ASSERT_EQ(da_length(arr), (size_t)0);
	da_free(arr);
}

/* --- da_extend --- */

static void test_extend_into_empty_array(void) {
	int *arr = da_new(int);
	int src[] = {10, 20, 30};
	da_extend(arr, src, 3);
	ASSERT_EQ(da_length(arr), (size_t)3);
	ASSERT_EQ(arr[0], 10);
	ASSERT_EQ(arr[1], 20);
	ASSERT_EQ(arr[2], 30);
	da_free(arr);
}

static void test_extend_appends_after_existing(void) {
	int *arr = da_new(int);
	da_append(arr, 1);
	da_append(arr, 2);
	int src[] = {3, 4, 5};
	da_extend(arr, src, 3);
	ASSERT_EQ(da_length(arr), (size_t)5);
	for (size_t i = 0; i < 5; i++)
		ASSERT_EQ(arr[i], (int)(i + 1));
	da_free(arr);
}

static void test_extend_triggers_growth(void) {
	int *arr = da_new(int);
	int src[20];
	for (int i = 0; i < 20; i++) src[i] = i;
	da_extend(arr, src, 20);
	ASSERT_EQ(da_length(arr), (size_t)20);
	for (size_t i = 0; i < 20; i++)
		ASSERT_EQ(arr[i], (int)i);
	da_free(arr);
}

static void test_extend_within_reserved_capacity(void) {
	int *arr = da_new(int);
	da_reserve(arr, 10);
	int src[] = {1, 2, 3, 4, 5};
	da_extend(arr, src, 5);
	ASSERT_EQ(da_capacity(arr), (size_t)10);  /* no growth — fits in reserve */
	ASSERT_EQ(da_length(arr), (size_t)5);
	da_free(arr);
}

/* --- da_clone --- */

static void test_clone_has_same_elements(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 5; i++)
		da_append(arr, i * 2);
	int *copy = da_copy(arr);
	ASSERT_EQ(da_length(copy), da_length(arr));
	for (size_t i = 0; i < 5; i++)
		ASSERT_EQ(copy[i], arr[i]);
	da_free(arr);
	da_free(copy);
}

static void test_clone_is_independent(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 3; i++)
		da_append(arr, i);
	int *copy = da_copy(arr);
	arr[0] = 99;
	da_append(arr, 100);
	ASSERT_EQ(copy[0], 0);			/* original mutation didn't affect clone */
	ASSERT_EQ(da_length(copy), (size_t)3);
	da_free(arr);
	da_free(copy);
}

static void test_clone_of_empty_array(void) {
	int *arr = da_new(int);
	int *copy = da_copy(arr);
	ASSERT_EQ(da_length(copy), (size_t)0);
	da_append(copy, 42);			  /* clone should be usable after cloning empty */
	ASSERT_EQ(da_length(copy), (size_t)1);
	ASSERT_EQ(da_length(arr), (size_t)0);
	da_free(arr);
	da_free(copy);
}

static void test_clone_capacity_equals_count(void) {
	int *arr = da_new(int);
	da_reserve(arr, 100);
	for (int i = 0; i < 5; i++)
		da_append(arr, i);
	int *copy = da_copy(arr);
	ASSERT_EQ(da_capacity(copy), (size_t)5);  /* clone is tight: capacity == count */
	ASSERT_EQ(da_length(copy), (size_t)5);
	da_free(arr);
	da_free(copy);
}

int main(void) {
	test_clear_resets_length();
	test_clear_preserves_capacity();
	test_can_append_after_clear();
	test_is_empty_on_new_array();
	test_is_empty_false_after_append();
	test_is_empty_true_after_clear();
	test_swap_remove_middle();
	test_swap_remove_first();
	test_swap_remove_last();
	test_swap_remove_only_element();
	test_extend_into_empty_array();
	test_extend_appends_after_existing();
	test_extend_triggers_growth();
	test_extend_within_reserved_capacity();
	test_clone_has_same_elements();
	test_clone_is_independent();
	test_clone_of_empty_array();
	test_clone_capacity_equals_count();
	printf("test_dynarr_extras: all tests passed\n");
	return 0;
}
