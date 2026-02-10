#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "ds/array.h"

Array *array_create(size_t initial_capacity)
{
    if (initial_capacity == 0)
        return NULL;

    // alocate struct
    Array *arr = malloc(sizeof(Array));
    if (!arr)
        return NULL;

    // initiate metadata
    arr->length = 0;
    arr->capacity = initial_capacity;

    // alocate buffer
    arr->data = malloc(initial_capacity * sizeof(void *));
    if (!arr->data)
    {
        free(arr);
        return NULL;
    }

    return arr;
}

void array_destroy(Array *arr)
{
    if (!arr)
        return;

    free(arr->data);
    free(arr);
}

size_t array_length(const Array *arr)
{
    if (!arr)
        return 0;

    return arr->length;
}

size_t array_capacity(const Array *arr)
{
    if (!arr)
        return 0;

    return arr->capacity;
}

bool array_is_empty(const Array *arr)
{
    if (!arr)
        return true;

    return arr->length == 0;
}

void *array_get(const Array *arr, size_t index)
{
    if (!arr)
        return NULL;

    if (index >= arr->length)
        return NULL;

    return arr->data[index];
}

bool array_set(Array *arr, size_t index, void *value)
{
    if (!arr)
        return false;

    if (index >= arr->length)
        return false;

    arr->data[index] = value;
    return true;
}

bool array_push(Array *arr, void *value)
{
    if (!arr)
        return false;

    if (arr->length == arr->capacity)
    {
        if (arr->capacity == SIZE_MAX)
            return false;

        size_t new_capacity = 0;
        if (arr->capacity > SIZE_MAX / 2)
            new_capacity = SIZE_MAX;
        else
            new_capacity = arr->capacity == 0 ? 1 : arr->capacity * 2;

        void **new_data = realloc(arr->data, new_capacity * sizeof(void *));
        if (!new_data)
            return false;
        arr->data = new_data;
        arr->capacity = new_capacity;
    }

    arr->data[arr->length] = value;
    arr->length += 1;

    return true;
}

void *array_pop(Array *arr)
{
    if (!arr)
        return NULL;

    if (arr->length == 0)
        return NULL;

    arr->length -= 1;

    void *value = arr->data[arr->length];

    if (arr->length * 4 < arr->capacity)
    {
        size_t new_capacity = arr->capacity / 2;
        void **new_data = realloc(arr->data, new_capacity * sizeof(void *));
        if (new_data)
        {
            arr->data = new_data;
            arr->capacity = new_capacity;
        }
    }

    return value;
}

bool array_insert(Array *arr, size_t index, void *value)
{
    if (!arr)
        return false;

    if (index > arr->length)
        return false;

    if (arr->length == arr->capacity)
    {
        if (arr->capacity == SIZE_MAX)
            return false;

        size_t new_capacity;
        if (arr->capacity > SIZE_MAX / 2)
            new_capacity = SIZE_MAX;
        else
            new_capacity = arr->capacity == 0 ? 1 : arr->capacity * 2;

        void **new_data = realloc(arr->data, new_capacity * sizeof(void *));
        if (!new_data)
            return false;

        arr->data = new_data;
        arr->capacity = new_capacity;
    }

    for (size_t i = arr->length; i > index; i--)
    {
        arr->data[i] = arr->data[i - 1];
    }

    arr->data[index] = value;

    arr->length += 1;

    return true;
}

bool array_remove(Array *arr, size_t index)
{
    if (!arr)
        return false;

    if (index >= arr->length)
        return false;

    for (size_t i = index; i < arr->length - 1; i++)
    {
        arr->data[i] = arr->data[i + 1];
    }

    arr->data[arr->length - 1] = NULL;
    arr->length -= 1;

    if (arr->length * 4 <= arr->capacity && arr->capacity > 1)
    {
        size_t new_capacity = arr->capacity / 2;
        void **new_data = realloc(arr->data, new_capacity * sizeof(void *));
        if (new_data)
        {
            arr->data = new_data;
            arr->capacity = new_capacity;
        }
    }

    return true;
}

bool array_reserve(Array *arr, size_t new_capacity)
{
    if (!arr)
        return false;

    if (new_capacity < arr->capacity)
        return true;

    void **new_data = realloc(arr->data, new_capacity * sizeof(void *));
    if (!new_data)
        return false;

    arr->capacity = new_capacity;

    return true;
}

bool array_shrink_to_fit(Array *arr)
{
    if (!arr)
        return false;

    if (arr->capacity == arr->length)
        return true;

    if (arr->length == 0)
    {
        free(arr->data);
        arr->data = NULL;
        arr->capacity = 0;
        return true;
    }

    void **new_data = realloc(arr->data, arr->length * sizeof(void *));
    if (!new_data)
        return false;

    arr->data = new_data;
    arr->capacity = arr->length;

    return true;
}