#include "reorganize_string.h"

#include "heap.h"
#include "vec.h"

char *reorganize_string(const char *s) {
    int count[26] = {0};
    for (; *s; s++) count[*s - 'a']++;
    Heap heap = {0}; /* the most frequent letter on top */
    for (int c = 0; c < 26; c++) {
        if (count[c] > 0) heap_push(&heap, -count[c], 0, c);
    }
    StrBuf out = {0};
    int waiting = -1; /* the last letter, which may not come next */
    while (heap.len > 0) {
        int c = (int)heap_pop(&heap).value;
        sb_char(&out, (char)('a' + c));
        count[c]--;
        if (waiting >= 0) heap_push(&heap, -count[waiting], 0, waiting);
        waiting = count[c] > 0 ? c : -1;
    }
    heap_free(&heap);
    if (waiting >= 0) out.len = 0; /* no place is left for the rest */
    return sb_take(&out);
}
