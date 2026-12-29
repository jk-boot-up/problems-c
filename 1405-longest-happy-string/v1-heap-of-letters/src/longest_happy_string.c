#include "longest_happy_string.h"

#include <stdbool.h>

#include "heap.h"
#include "vec.h"

/* Returns whether the text ends with this letter twice. */
static bool ends_with_two(const StrBuf *text, char letter) {
    return text->len >= 2 && text->data[text->len - 1] == letter && text->data[text->len - 2] == letter;
}

char *longest_diverse_string(int a, int b, int c) {
    int counts[] = {a, b, c};
    Heap heap = {0}; /* the letter with the most copies left on top */
    StrBuf out = {0};
    for (int i = 0; i < 3; i++) {
        if (counts[i] > 0) heap_push(&heap, -counts[i], 0, 'a' + i);
    }
    while (heap.len > 0) {
        HeapItem most = heap_pop(&heap);
        if (ends_with_two(&out, (char)most.value)) {
            if (heap.len == 0) break;
            HeapItem second = heap_pop(&heap);
            heap_push(&heap, most.key, 0, most.value);
            most = second;
        }
        sb_char(&out, (char)most.value);
        if (most.key + 1 < 0) heap_push(&heap, most.key + 1, 0, most.value);
    }
    heap_free(&heap);
    return sb_take(&out);
}
