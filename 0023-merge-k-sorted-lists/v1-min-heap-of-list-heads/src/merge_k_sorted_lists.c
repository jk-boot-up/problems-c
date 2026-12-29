#include "merge_k_sorted_lists.h"

#include <stdlib.h>

#include "heap.h"
#include "list_node.h"

ListNode *merge_k_lists(ListNode **lists, int k) {
    Heap heap = {0}; /* the value of a list's head -> the index of the list */
    for (int i = 0; i < k; i++) {
        if (lists[i]) heap_push(&heap, lists[i]->val, i, i);
    }
    ListNode dummy = {0, NULL}, *tail = &dummy;
    while (heap.len > 0) {
        int i = (int)heap_pop(&heap).value;
        tail = tail->next = lists[i];
        lists[i] = lists[i]->next;
        if (lists[i]) heap_push(&heap, lists[i]->val, i, i);
    }
    heap_free(&heap);
    return dummy.next;
}
