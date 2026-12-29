#ifndef MY_LINKED_LIST_H
#define MY_LINKED_LIST_H

/* A linked list with access by index (from 0). Release it with my_linked_list_free. */
typedef struct MyLinkedList MyLinkedList;

MyLinkedList *my_linked_list_create(void);
/* Returns the value at the index, or -1 if there is none. */
int my_linked_list_get(const MyLinkedList *l, int index);
void my_linked_list_add_at_head(MyLinkedList *l, int val);
void my_linked_list_add_at_tail(MyLinkedList *l, int val);
/* Inserts val in front of the index; index == length appends, and a larger index changes nothing. */
void my_linked_list_add_at_index(MyLinkedList *l, int index, int val);
/* Deletes the node at the index if there is one. */
void my_linked_list_delete_at_index(MyLinkedList *l, int index);
void my_linked_list_free(MyLinkedList *l);

#endif
