#include "remove_k_digits.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

char *remove_k_digits(const char *num, int k) {
    char *stack = xmalloc(strlen(num) + 1);
    int size = 0, start = 0;
    for (; *num; num++) {
        for (; k > 0 && size > 0 && stack[size - 1] > *num; k--) size--;
        stack[size++] = *num;
    }
    size -= k; /* the rest ascends, so its last digits are the largest */
    while (start < size - 1 && stack[start] == '0') start++;
    char *result = size == 0 ? copy_str("0") : copy_mem(stack + start, size - start);
    free(stack);
    return result;
}
