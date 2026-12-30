#include "excel_column_title.h"

#include <stdlib.h>

#include "alloc.h"

char *convert_to_title(int column) {
    long long index = column - 1LL, size = 26; /* index among the names of this length */
    int length = 1;
    for (; index >= size; length++) {
        index -= size;
        size *= 26;
    }
    char *title = xmalloc((size_t)length + 1);
    title[length] = '\0';
    for (int i = length - 1; i >= 0; i--) {
        title[i] = (char)('A' + index % 26);
        index /= 26;
    }
    return title;
}
