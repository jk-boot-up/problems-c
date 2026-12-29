#include "largest_odd_number.h"

#include <string.h>

#include "util.h"

char *largest_odd_number(const char *num) {
    int end = (int)strlen(num);
    while (end > 0 && (num[end - 1] - '0') % 2 == 0) end--;
    return copy_mem(num, end);
}
