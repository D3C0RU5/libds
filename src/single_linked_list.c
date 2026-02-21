
#include <stdlib.h>
#include "ds/single_linked_list.h"

SLinkedList *list_create(void)
{
    SLinkedList *list = malloc(sizeof(SLinkedList));
    if (!list)
        return NULL;

    list->head = NULL;
    list->tail = NULL;
    list->length = 0;

    return list;
}

void list_destroy(SLinkedList *list)
{
    if (!list)
        return;

    Node *current = list->head;
    while (current)
    {
        Node *next = current->next;
        free(current);
        current = next;
    }

    free(list);
}