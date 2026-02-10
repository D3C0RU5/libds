#ifndef SIZE_MAX
#define SIZE_MAX ((size_t)-1)
#endif

#ifndef ARRAY_H
#define ARRAY_H

#include <stddef.h>
#include <stdbool.h>

typedef struct
{
    size_t length;
    size_t capacity;
    void **data;
} Array;

/* Lifecycle */
Array *array_create(size_t capacity);
void array_destroy(Array *arr);

/* State */
size_t array_length(const Array *arr);
size_t array_capacity(const Array *arr);
bool array_is_empty(const Array *arr);

/* Access */
void *array_get(const Array *arr, size_t index);
bool array_set(Array *arr, size_t index, void *value);

/* Modification */
bool array_push(Array *arr, void *value);
void *array_pop(Array *arr);
bool array_insert(Array *arr, size_t index, void *value);
bool array_remove(Array *arr, size_t index);

/* Capacity */
bool array_reserve(Array *arr, size_t new_capacity);
bool array_shrink_to_fit(Array *arr);

#endif