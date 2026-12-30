#include "add_two_numbers.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "list_node.h"
#include "util.h"

/* C has no big integers, so a number is a string of digits, the most significant one first. */
static char *number(const ListNode *list) {
    int n = list_length(list);
    char *digits = xmalloc((size_t)n + 1);
    digits[n] = '\0';
    for (; list; list = list->next) digits[--n] = (char)('0' + list->val);
    return digits;
}

/* Adds two such numbers as on paper; the result has one digit more than the longer one, possibly a leading 0. */
static char *add(const char *a, const char *b) {
    int i = (int)strlen(a), j = (int)strlen(b), k = imax(i, j) + 1, carry = 0;
    char *sum = xmalloc((size_t)k + 1);
    sum[k] = '\0';
    while (k > 0) {
        if (i > 0) carry += a[--i] - '0';
        if (j > 0) carry += b[--j] - '0';
        sum[--k] = (char)('0' + carry % 10);
        carry /= 10;
    }
    return sum;
}

ListNode *add_two_numbers(const ListNode *l1, const ListNode *l2) {
    char *a = number(l1), *b = number(l2), *sum = add(a, b);
    const char *digit = sum;
    if (digit[0] == '0' && digit[1] != '\0') digit++; /* no leading zero */
    ListNode *head = NULL;
    for (; *digit; digit++) head = list_node(*digit - '0', head);
    free(a);
    free(b);
    free(sum);
    return head;
}
