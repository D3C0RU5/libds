#include "unity.h"
#include "ds/single_linked_list.h"

void setUp() {};

void tearDown() {};

// CREATE
#pragma region Create Tests
void test_create_should_initialize_list_with_expected_values(void)
{
    SLinkedList *list = list_create();

    TEST_ASSERT_NOT_NULL(list);
    TEST_ASSERT_NULL(list->head);
    TEST_ASSERT_NULL(list->tail);
    TEST_ASSERT_EQUAL_size_t(0, list->length);
}
#pragma endregion

// DESTROY
#pragma region Destroy Tests
void test_destroy_return_void_when_list_is_NULL(void)
{
    SLinkedList *list = list_create();
    TEST_ASSERT_NOT_NULL(list);
    list_destroy(list);
    TEST_ASSERT_TRUE(1);
}

void test_destroy_free_empty_list(void)
{
    SLinkedList *list = list_create();
    int a = 1, b = 2, c = 3;
    list_push_back(list, &a);
    list_push_back(list, &b);
    list_push_back(list, &c);

    list_destroy(list);

    TEST_ASSERT_TRUE(1);
}

void test_destroy_free_list_with_elements(void)
{
    SLinkedList *list = list_create();
}
#pragma endregion

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_create_should_initialize_list_with_expected_values);

    RUN_TEST(test_destroy_return_void_when_list_is_NULL);
    RUN_TEST(test_destroy_free_empty_list);
    RUN_TEST(test_destroy_free_list_with_elements);

    return UNITY_END();
}