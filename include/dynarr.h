#pragma once
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "mylib.h"

typedef struct {
	size_t count;
	size_t capacity;
} DynArrHeader;

void* new_header(void);
void* copy_header(void *arr, size_t elem_size);

#define da_header(arr) ((DynArrHeader*)(arr) - 1)

#define da_new(type) new_header()

#define da_append(arr, elem) do { \
		exists(arr); \
		DynArrHeader* h = da_header(arr); \
		if (h->count == h->capacity) { \
			size_t new_cap = h->capacity == 0 ? 8 : h->capacity + h->capacity / 2; \
			void*tmp = realloc(h, sizeof(DynArrHeader) + new_cap * sizeof(elem)); \
			exists(tmp); \
			h = tmp; \
			h->capacity = new_cap; \
		} \
		arr = (void*)(h + 1); \
		arr[h->count++] = elem; \
	} while (0)

#define da_reserve(arr, n) do { \
		DynArrHeader* h = da_header(arr); \
		if ((n) > h->capacity) { \
			void* tmp = realloc(h, sizeof(DynArrHeader) + (n) * sizeof(*(arr))); \
			exists(tmp); \
			h = tmp; \
			h->capacity = (n); \
			arr = (void*)(h + 1); \
		} \
	} while (0)

#define da_free(arr) do { \
		free(da_header(arr)); \
	} while (0)

#define da_length(arr)   da_header(arr)->count
#define da_capacity(arr) da_header(arr)->capacity
#define da_last(arr)     (arr)[da_header(arr)->count - 1]
#define da_pop(arr)      (arr)[--da_header(arr)->count]
#define da_get(arr, i)   (assert((i) < da_header(arr)->count), (arr)[(i)])

#define da_empty(arr) (da_header(arr)->count == 0)

#define da_clear(arr) do { da_header(arr)->count = 0; } while (0)

#define da_swap_remove(arr, i) do { \
		DynArrHeader* h = da_header(arr); \
		assert((i) < h->count); \
		(arr)[(i)] = (arr)[h->count - 1]; \
		h->count--; \
	} while (0)

#define da_extend(arr, ptr, n) do { \
		size_t _n = (n); \
		size_t _count = da_header(arr)->count; \
		da_reserve(arr, _count + _n); \
		memcpy((arr) + _count, (ptr), _n * sizeof(*(arr))); \
		da_header(arr)->count = _count + _n; \
	} while (0)

#define da_copy(arr) copy_header((void*)(arr), sizeof(*(arr)))
