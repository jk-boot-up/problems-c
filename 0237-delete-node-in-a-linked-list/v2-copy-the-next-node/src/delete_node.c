#include "delete_node.h"

#include <stdlib.h>

#include "list_node.h"

void delete_node(ListNode *node) {
    ListNode *gone = node->next;
    *node = *gone;
    free(gone);
}
