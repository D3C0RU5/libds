#ifndef SINGLE_LINKED_LIST_H
#define SINGLE_LINKED_LIST_H

#include <stddef.h>
#include <stdbool.h>

/**
 * @brief Node structure for singly linked list.
 */
typedef struct Node
{
    void *data;        /**< Pointer to stored data */
    struct Node *next; /**< Pointer to next node */
} Node;

/**
 * @brief Singly linked list structure.
 */
typedef struct
{
    Node *head;    /**< Pointer to first node */
    Node *tail;    /**< Pointer to last node */
    size_t length; /**< Number of elements in the list */
} SLinkedList;

/**
 * @brief Creates a new empty linked list.
 *
 * @return Pointer to newly allocated list, or NULL on failure.
 */
SLinkedList *list_create(void);

/**
 * @brief Destroys a linked list and frees all nodes.
 *
 * Does NOT free the data stored inside nodes.
 *
 * @param list Pointer to the list.
 */
void list_destroy(SLinkedList *list);

/**
 * @brief Inserts an element at the beginning of the list.
 *
 * @param list Pointer to the list.
 * @param data Pointer to data to insert.
 * @return true on success, false on failure.
 */
bool list_push_front(SLinkedList *list, void *data);

/**
 * @brief Inserts an element at the end of the list.
 *
 * @param list Pointer to the list.
 * @param data Pointer to data to insert.
 * @return true on success, false on failure.
 */
bool list_push_back(SLinkedList *list, void *data);

/**
 * @brief Inserts an element at a specific index.
 *
 * @param list Pointer to the list.
 * @param index Position to insert (0 <= index <= length).
 * @param data Pointer to data to insert.
 * @return true on success, false if index is invalid or allocation fails.
 */
bool list_insert(SLinkedList *list, size_t index, void *data);

/**
 * @brief Removes and returns the first element.
 *
 * @param list Pointer to the list.
 * @return Pointer to removed data, or NULL if list is empty.
 */
void *list_pop_front(SLinkedList *list);

/**
 * @brief Removes and returns the last element.
 *
 * @param list Pointer to the list.
 * @return Pointer to removed data, or NULL if list is empty.
 */
void *list_pop_back(SLinkedList *list);

/**
 * @brief Removes and returns element at specific index.
 *
 * @param list Pointer to the list.
 * @param index Position to remove.
 * @return Pointer to removed data, or NULL if index invalid.
 */
void *list_remove(SLinkedList *list, size_t index);

/**
 * @brief Returns data at specific index.
 *
 * @param list Pointer to the list.
 * @param index Position to access.
 * @return Pointer to data, or NULL if index invalid.
 */
void *list_get(SLinkedList *list, size_t index);

/**
 * @brief Updates value at specific index.
 *
 * @param list Pointer to the list.
 * @param index Position to update.
 * @param data New data pointer.
 * @return true if successful, false if index invalid.
 */
bool list_set(SLinkedList *list, size_t index, void *data);

/**
 * @brief Returns number of elements in list.
 *
 * @param list Pointer to the list.
 * @return Number of elements.
 */
size_t list_length(SLinkedList *list);

/**
 * @brief Checks whether list is empty.
 *
 * @param list Pointer to the list.
 * @return true if empty, false otherwise.
 */
bool list_is_empty(SLinkedList *list);

/**
 * @brief Removes all elements from the list.
 *
 * Frees all nodes but does NOT free stored data.
 *
 * @param list Pointer to the list.
 * @return true on success, false if list is NULL.
 */
bool list_clear(SLinkedList *list);

#endif