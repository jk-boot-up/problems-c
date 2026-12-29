//// h
/*
 * Returns a longest text with at most a letters 'a', b letters 'b' and c letters 'c' in which no letter occurs three times
 * in a row. The caller frees it.
 */
char *longest_diverse_string(int a, int b, int c);
//// v1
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
//// v2
char *longest_diverse_string(int a, int b, int c) {
    int left[] = {a, b, c};
    StrBuf out = {0};
    while (true) {
        int best = -1; /* the letter with the most copies left that is allowed here */
        for (int i = 0; i < 3; i++) {
            int n = out.len;
            bool blocked = n >= 2 && out.data[n - 1] == 'a' + i && out.data[n - 2] == 'a' + i;
            if (left[i] > 0 && !blocked && (best < 0 || left[i] > left[best])) best = i;
        }
        if (best < 0) return sb_take(&out);
        sb_char(&out, (char)('a' + best));
        left[best]--;
    }
}
//// sub
Repeatedly try the letters from most to fewest remaining copies. Append the first one that would not create => Repeatedly look for the letter with the most remaining copies. Append it, but leave out a letter that would create
(sorting three items is constant) => (comparing three letters is constant)
//// test
static void check(int a, int b, int c, int length) {
    char *s = longest_diverse_string(a, b, c);
    int count[128] = {0};
    CHECK_INT(length, strlen(s));
    CHECK(!strstr(s, "aaa") && !strstr(s, "bbb") && !strstr(s, "ccc"));
    for (int i = 0; s[i]; i++) count[(int)s[i]]++;
    CHECK(count['a'] <= a && count['b'] <= b && count['c'] <= c);
    free(s);
}

TEST(examples) {
    check(1, 1, 7, 8);
    check(7, 1, 0, 5);
    check(2, 2, 1, 5);
    check(0, 0, 5, 2);
    check(4, 4, 4, 12);
}
