#include "dynarr.h"

void* new_header(void) {
	DynArrHeader* h = calloc(1, sizeof(DynArrHeader));
	exists(h);

	return (void*)(h + 1);
}

void* copy_header(void *arr, size_t elem_size) {
	exists(arr);
	DynArrHeader* h = (DynArrHeader*)arr - 1;
	DynArrHeader* new_h = malloc(sizeof(DynArrHeader) + h->count * elem_size);
	exists(new_h);

	new_h->count    = h->count;
	new_h->capacity = h->count;
	memcpy(new_h + 1, h + 1, h->count * elem_size);
	return (void*)(new_h + 1);
}
