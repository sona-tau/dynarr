#include <stdio.h>
#include "test.h"
#include "dynarr.h"

static void test_da_last(void) {
	int *arr = da_new(int);
	da_append(arr, 10);
	da_append(arr, 20);
	da_append(arr, 30);
	ASSERT_EQ(da_last(arr), 30);
	da_free(arr);
}

static void test_da_last_updates_after_append(void) {
	int *arr = da_new(int);
	da_append(arr, 1);
	ASSERT_EQ(da_last(arr), 1);
	da_append(arr, 2);
	ASSERT_EQ(da_last(arr), 2);
	da_free(arr);
}

static void test_da_pop_returns_last_element(void) {
	int *arr = da_new(int);
	da_append(arr, 1);
	da_append(arr, 2);
	da_append(arr, 3);
	ASSERT_EQ(da_pop(arr), 3);
	da_free(arr);
}

static void test_da_pop_decrements_length(void) {
	int *arr = da_new(int);
	da_append(arr, 1);
	da_append(arr, 2);
	da_append(arr, 3);
	(void)da_pop(arr);
	ASSERT_EQ(da_length(arr), (size_t)2);
	da_free(arr);
}

static void test_da_pop_sequence(void) {
	int *arr = da_new(int);
	for (int i = 1; i <= 5; i++)
		da_append(arr, i);
	for (int i = 5; i >= 1; i--) {
		ASSERT_EQ(da_pop(arr), i);
		ASSERT_EQ(da_length(arr), (size_t)(i - 1));
	}
	da_free(arr);
}

static void test_da_pop_does_not_shrink_capacity(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 8; i++)
		da_append(arr, i);
	size_t cap = da_capacity(arr);
	(void)da_pop(arr);
	ASSERT_EQ(da_capacity(arr), cap);
	da_free(arr);
}

static void test_da_get(void) {
	int *arr = da_new(int);
	for (int i = 0; i < 10; i++)
		da_append(arr, i * 3);
	for (size_t i = 0; i < 10; i++)
		ASSERT_EQ(da_get(arr, i), (int)(i * 3));
	da_free(arr);
}

static void test_da_get_single_element(void) {
	int *arr = da_new(int);
	da_append(arr, 42);
	ASSERT_EQ(da_get(arr, 0), 42);
	da_free(arr);
}

int main(void) {
	test_da_last();
	test_da_last_updates_after_append();
	test_da_pop_returns_last_element();
	test_da_pop_decrements_length();
	test_da_pop_sequence();
	test_da_pop_does_not_shrink_capacity();
	test_da_get();
	test_da_get_single_element();
	printf("test_dynarr_access: all tests passed\n");
	return 0;
}
