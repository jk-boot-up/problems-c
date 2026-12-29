#include "binary_list_to_integer.h"

#include <stdlib.h>

#include "list_node.h"
#include "vec.h"

int get_decimal_value(const ListNode *head) {
    StrBuf bits = {0};
    for (; head; head = head->next) sb_char(&bits, (char)('0' + head->val));
    char *text = sb_take(&bits);
    int value = (int)strtol(text, NULL, 2);
    free(text);
    return value;
}
