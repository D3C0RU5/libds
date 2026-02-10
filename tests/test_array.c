#include "unity.h"
#include "ds/array.h"

void setUp() {};

void tearDown() {};

// CREATE
void test_array_create_should_initialize_correctly(void)
{
    size_t capacity = 8;

    Array *arr = array_create(capacity);

    TEST_ASSERT_NOT_NULL(arr);
    TEST_ASSERT_EQUAL_size_t(capacity, arr->capacity);
    TEST_ASSERT_EQUAL_size_t(0, arr->length);
    TEST_ASSERT_NOT_NULL(arr->data);

    array_destroy(arr);
}

void test_array_create_with_zero_capacity_should_fail(void)
{
    Array *arr = array_create(0);

    TEST_ASSERT_NULL(arr);
}

// DESTROY
void test_array_destroy_null_safe(void)
{
    array_destroy(NULL);
    TEST_PASS();
}

void test_array_destroy_valid(void)
{
    Array *arr = array_create(4);
    TEST_ASSERT_NOT_NULL(arr);

    array_destroy(arr);
}

// LENGTH
void test_array_length_null(void)
{
    size_t length = array_length(NULL);
    TEST_ASSERT_EQUAL_size_t(0, length);
}

void test_array_length_new_array(void)
{
    Array *arr = array_create(4);
    size_t length = array_length(arr);
    TEST_ASSERT_EQUAL_size_t(0, length);
    array_destroy(arr);
}

void test_array_length_after_push(void)
{
    Array *arr = array_create(4);
    size_t length = array_length(arr);
    TEST_ASSERT_EQUAL_size_t(0, length);
    array_destroy(arr);
}

// CAPACITY
void test_array_capacity_when_is_null_should_return_zero(void)
{
    size_t length = array_capacity(NULL);
    TEST_ASSERT_EQUAL_size_t(0, length);
}

void test_array_capacity_should_return_initial_capacity(void)
{
    size_t capacity = 4;
    Array *arr = array_create(capacity);
    size_t length = array_capacity(arr);
    TEST_ASSERT_EQUAL_size_t(capacity, length);
    array_destroy(arr);
}

// IS EMPTY
void test_array_is_empty_null(void)
{
    TEST_ASSERT_TRUE(array_is_empty(NULL));
}

void test_array_is_empty_new_array(void)
{
    Array *arr = array_create(4);
    TEST_ASSERT_TRUE(array_is_empty(arr));
    array_destroy(arr);
}

// void test_array_is_empty_after_push(void)
// {
//     Array *arr = array_create(8);
//     int x = 42;

//     array_push(arr, &x);

//     TEST_ASSERT_FALSE(array_is_empty(arr));
//     array_destroy(arr);
// }

// GET
void test_array_get_null_array_should_return_null(void)
{
    TEST_ASSERT_NULL(array_get(NULL, 0));
}

void test_array_get_return_null_when_out_of_the_bounds(void)
{
    Array *arr = array_create(4);
    TEST_ASSERT_NULL(array_get(arr, 0));

    array_destroy(arr);
}

void test_array_get_valid_return_value(void)
{
    Array *arr = array_create(4);

    int x = 42;
    array_push(arr, &x);

    int *value = array_get(arr, 0);

    TEST_ASSERT_NOT_NULL(value);
    TEST_ASSERT_EQUAL_INT(42, *value);

    array_destroy(arr);
}

// SET
void test_array_set_null_array(void)
{
    TEST_ASSERT_FALSE(array_set(NULL, 0, NULL));
}

void test_array_set_out_of_bounds(void)
{
    Array *arr = array_create(4);
    int x = 10;

    TEST_ASSERT_FALSE(array_set(arr, 0, &x));
    array_destroy(arr);
}

void test_array_set_valid(void)
{
    Array *arr = array_create(4);

    int a = 1;
    int b = 2;

    array_push(arr, &a);
    TEST_ASSERT_TRUE(array_set(arr, 0, &b));

    int *value = array_get(arr, 0);
    TEST_ASSERT_EQUAL_INT(2, *value);

    array_destroy(arr);
}

// ===== Teste do array_push =====
void test_array_push_basic(void)
{
    int a = 10, b = 20;
    Array *arr = array_create(4);

    TEST_ASSERT_TRUE(array_push(arr, &a));
    TEST_ASSERT_TRUE(array_push(arr, &b));

    TEST_ASSERT_EQUAL_size_t(2, array_length(arr));
    TEST_ASSERT_EQUAL_PTR(&a, array_get(arr, 0));
    TEST_ASSERT_EQUAL_PTR(&b, array_get(arr, 1));
}

void test_array_push_resize(void)
{
    Array *arr = array_create(4);
    int values[5] = {1, 2, 3, 4, 5};

    for (int i = 0; i < 5; i++)
    {
        TEST_ASSERT_TRUE(array_push(arr, &values[i]));
    }

    TEST_ASSERT_EQUAL_size_t(5, array_length(arr));
    TEST_ASSERT_TRUE(array_capacity(arr) >= 5); // capacidade deve ter aumentado
}

// ===== Teste do array_pop =====
void test_array_pop_basic(void)
{
    Array *arr = array_create(4);
    int a = 10, b = 20;

    array_push(arr, &a);
    array_push(arr, &b);

    void *value = array_pop(arr);
    TEST_ASSERT_EQUAL_PTR(&b, value);
    TEST_ASSERT_EQUAL_size_t(1, array_length(arr));

    value = array_pop(arr);
    TEST_ASSERT_EQUAL_PTR(&a, value);
    TEST_ASSERT_EQUAL_size_t(0, array_length(arr));

    value = array_pop(arr);
    TEST_ASSERT_NULL(value);
}

void test_array_pop_resize_down(void)
{
    Array *arr = array_create(4);
    int values[8];
    for (int i = 0; i < 8; i++)
        values[i] = i;

    for (int i = 0; i < 8; i++)
        array_push(arr, &values[i]);

    size_t capacity_before = array_capacity(arr);

    for (int i = 0; i < 7; i++)
        array_pop(arr);

    size_t capacity_after = array_capacity(arr);

    TEST_ASSERT_TRUE(capacity_after < capacity_before);
}

// ===== Teste do array_insert =====
void test_array_insert_beginning(void)
{
    Array *arr = array_create(2);
    int a = 10, b = 20, c = 30;

    array_push(arr, &b);
    array_push(arr, &c);

    TEST_ASSERT_TRUE(array_insert(arr, 0, &a));

    TEST_ASSERT_EQUAL_size_t(3, array_length(arr));
    TEST_ASSERT_EQUAL_PTR(&a, array_get(arr, 0));
    TEST_ASSERT_EQUAL_PTR(&b, array_get(arr, 1));
    TEST_ASSERT_EQUAL_PTR(&c, array_get(arr, 2));

    array_destroy(arr);
}

void test_array_insert_middle(void)
{
    Array *arr = array_create(2);
    int a = 1, b = 2, c = 3;

    array_push(arr, &a);
    array_push(arr, &c);

    TEST_ASSERT_TRUE(array_insert(arr, 1, &b));

    TEST_ASSERT_EQUAL_size_t(3, array_length(arr));
    TEST_ASSERT_EQUAL_PTR(&a, array_get(arr, 0));
    TEST_ASSERT_EQUAL_PTR(&b, array_get(arr, 1));
    TEST_ASSERT_EQUAL_PTR(&c, array_get(arr, 2));

    array_destroy(arr);
}

void test_array_insert_end(void)
{
    Array *arr = array_create(2);
    int a = 1, b = 2;

    array_push(arr, &a);

    TEST_ASSERT_TRUE(array_insert(arr, 1, &b));

    TEST_ASSERT_EQUAL_size_t(2, array_length(arr));
    TEST_ASSERT_EQUAL_PTR(&a, array_get(arr, 0));
    TEST_ASSERT_EQUAL_PTR(&b, array_get(arr, 1));

    array_destroy(arr);
}

void test_array_insert_empty(void)
{
    Array *arr = array_create(2);
    int a = 100;

    TEST_ASSERT_TRUE(array_insert(arr, 0, &a));
    TEST_ASSERT_EQUAL_size_t(1, array_length(arr));
    TEST_ASSERT_EQUAL_PTR(&a, array_get(arr, 0));

    array_destroy(arr);
}

void test_array_insert_resize(void)
{
    Array *arr = array_create(2);
    int values[5] = {1, 2, 3, 4, 5};

    for (int i = 0; i < 5; i++)
    {
        TEST_ASSERT_TRUE(array_insert(arr, i, &values[i]));
    }

    TEST_ASSERT_EQUAL_size_t(5, array_length(arr));
    TEST_ASSERT_TRUE(array_capacity(arr) >= 5);

    for (int i = 0; i < 5; i++)
    {
        TEST_ASSERT_EQUAL_PTR(&values[i], array_get(arr, i));
    }

    array_destroy(arr);
}

void test_array_insert_invalid_index(void)
{
    Array *arr = array_create(2);
    int a = 10;

    TEST_ASSERT_FALSE(array_insert(arr, 1, &a));
    TEST_ASSERT_EQUAL_size_t(0, array_length(arr));

    array_destroy(arr);
}

// ===== Teste do array_remove =====
void test_array_remove_beginning(void)
{
    Array *arr = array_create(3);
    int a = 1, b = 2, c = 3;

    array_push(arr, &a);
    array_push(arr, &b);
    array_push(arr, &c);

    TEST_ASSERT_TRUE(array_remove(arr, 0));

    TEST_ASSERT_EQUAL_size_t(2, array_length(arr));
    TEST_ASSERT_EQUAL_PTR(&b, array_get(arr, 0));
    TEST_ASSERT_EQUAL_PTR(&c, array_get(arr, 1));

    array_destroy(arr);
}

void test_array_remove_middle(void)
{
    Array *arr = array_create(3);
    int a = 1, b = 2, c = 3;

    array_push(arr, &a);
    array_push(arr, &b);
    array_push(arr, &c);

    TEST_ASSERT_TRUE(array_remove(arr, 1));

    TEST_ASSERT_EQUAL_size_t(2, array_length(arr));
    TEST_ASSERT_EQUAL_PTR(&a, array_get(arr, 0));
    TEST_ASSERT_EQUAL_PTR(&c, array_get(arr, 1));

    array_destroy(arr);
}

void test_array_remove_end(void)
{
    Array *arr = array_create(3);
    int a = 1, b = 2, c = 3;

    array_push(arr, &a);
    array_push(arr, &b);
    array_push(arr, &c);

    TEST_ASSERT_TRUE(array_remove(arr, 2));

    TEST_ASSERT_EQUAL_size_t(2, array_length(arr));
    TEST_ASSERT_EQUAL_PTR(&a, array_get(arr, 0));
    TEST_ASSERT_EQUAL_PTR(&b, array_get(arr, 1));

    array_destroy(arr);
}

void test_array_remove_invalid_index(void)
{
    Array *arr = array_create(2);
    int a = 1;

    array_push(arr, &a);

    TEST_ASSERT_FALSE(array_remove(arr, 1));
    TEST_ASSERT_EQUAL_size_t(1, array_length(arr));

    array_destroy(arr);
}

void test_array_remove_empty(void)
{
    Array *arr = array_create(2);

    TEST_ASSERT_FALSE(array_remove(arr, 0));
    TEST_ASSERT_EQUAL_size_t(0, array_length(arr));

    array_destroy(arr);
}

void test_array_remove_resize(void)
{
    Array *arr = array_create(4);
    int values[4] = {1, 2, 3, 4};

    for (int i = 0; i < 4; i++)
        array_push(arr, &values[i]);

    size_t old_capacity = array_capacity(arr);

    array_remove(arr, 0);
    array_remove(arr, 0);
    array_remove(arr, 0);

    size_t new_capacity = array_capacity(arr);

    TEST_ASSERT_TRUE(new_capacity < old_capacity);
    TEST_ASSERT_EQUAL_size_t(1, array_length(arr));

    array_destroy(arr);
}

// ===== Teste do array_reserve =====
void test_array_reserve_increase(void)
{
    Array *arr = array_create(2);
    int a = 1, b = 2;
    array_push(arr, &a);
    array_push(arr, &b);

    size_t old_capacity = array_capacity(arr);

    TEST_ASSERT_TRUE(array_reserve(arr, old_capacity * 4));
    TEST_ASSERT_TRUE(array_capacity(arr) >= old_capacity * 4);

    array_destroy(arr);
}

void test_array_reserve_no_change(void)
{
    Array *arr = array_create(4);
    int a = 1;
    array_push(arr, &a);

    size_t old_capacity = array_capacity(arr);

    TEST_ASSERT_TRUE(array_reserve(arr, old_capacity - 1));
    TEST_ASSERT_EQUAL_size_t(old_capacity, array_capacity(arr));

    TEST_ASSERT_TRUE(array_reserve(arr, old_capacity));
    TEST_ASSERT_EQUAL_size_t(old_capacity, array_capacity(arr));

    array_destroy(arr);
}

void test_array_reserve_null(void)
{
    TEST_ASSERT_FALSE(array_reserve(NULL, 10));
}

// ===== Teste do array_shrink_to_fit =====
void test_array_shrink_to_fit_basic(void)
{
    Array *arr = array_create(8);
    int values[5] = {1, 2, 3, 4, 5};

    for (int i = 0; i < 5; i++)
        array_push(arr, &values[i]);

    TEST_ASSERT_TRUE(array_shrink_to_fit(arr));
    TEST_ASSERT_EQUAL_size_t(array_length(arr), array_capacity(arr));

    for (size_t i = 0; i < array_length(arr); i++)
        TEST_ASSERT_EQUAL_PTR(&values[i], array_get(arr, i));

    array_destroy(arr);
}

void test_array_shrink_to_fit_already_fit(void)
{
    Array *arr = array_create(5);
    int values[5] = {1, 2, 3, 4, 5};

    for (int i = 0; i < 5; i++)
        array_push(arr, &values[i]);

    size_t old_capacity = array_capacity(arr);

    TEST_ASSERT_TRUE(array_shrink_to_fit(arr));
    TEST_ASSERT_EQUAL_size_t(old_capacity, array_capacity(arr));

    array_destroy(arr);
}

void test_array_shrink_to_fit_empty(void)
{
    Array *arr = array_create(4);

    TEST_ASSERT_TRUE(array_shrink_to_fit(arr));
    TEST_ASSERT_EQUAL_size_t(0, array_capacity(arr));
    TEST_ASSERT_EQUAL_size_t(0, array_length(arr));

    array_destroy(arr);
}

void test_array_shrink_to_fit_null(void)
{
    TEST_ASSERT_FALSE(array_shrink_to_fit(NULL));
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_array_create_should_initialize_correctly);
    RUN_TEST(test_array_create_with_zero_capacity_should_fail);

    RUN_TEST(test_array_destroy_null_safe);
    RUN_TEST(test_array_destroy_valid);

    RUN_TEST(test_array_length_null);
    RUN_TEST(test_array_length_new_array);

    RUN_TEST(test_array_capacity_when_is_null_should_return_zero);
    RUN_TEST(test_array_capacity_should_return_initial_capacity);

    RUN_TEST(test_array_insert_beginning);
    RUN_TEST(test_array_insert_middle);
    RUN_TEST(test_array_insert_end);
    RUN_TEST(test_array_insert_empty);
    RUN_TEST(test_array_insert_resize);
    RUN_TEST(test_array_insert_invalid_index);

    RUN_TEST(test_array_remove_beginning);
    RUN_TEST(test_array_remove_middle);
    RUN_TEST(test_array_remove_end);
    RUN_TEST(test_array_remove_invalid_index);
    RUN_TEST(test_array_remove_empty);
    RUN_TEST(test_array_remove_resize);

    RUN_TEST(test_array_reserve_increase);
    RUN_TEST(test_array_reserve_no_change);
    RUN_TEST(test_array_reserve_null);

    RUN_TEST(test_array_shrink_to_fit_basic);
    RUN_TEST(test_array_shrink_to_fit_already_fit);
    RUN_TEST(test_array_shrink_to_fit_empty);
    RUN_TEST(test_array_shrink_to_fit_null);

    return UNITY_END();
}