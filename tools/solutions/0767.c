//// h
/* Returns the letters of s in an order without equal neighbours, or "" if there is none. The caller frees the text. */
char *reorganize_string(const char *s);
//// v1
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
//// v2
char *reorganize_string(const char *s) {
    int count[26] = {0}, n = (int)strlen(s), top = 0, pos = 0;
    for (int i = 0; i < n; i++) count[s[i] - 'a']++;
    for (int c = 1; c < 26; c++) {
        if (count[c] > count[top]) top = c;
    }
    if (count[top] > (n + 1) / 2) return copy_str("");
    char *out = copy_str(s);
    for (int k = 0; k < 26; k++) {
        int c = k == 0 ? top : k == top ? 0 : k; /* the most frequent letter first */
        for (; count[c] > 0; count[c]--) {
            if (pos >= n) pos = 1; /* the even places are full */
            out[pos] = (char)('a' + c);
            pos += 2;
        }
    }
    return out;
}
//// test
static void check_valid(const char *s) {
    char *out = reorganize_string(s);
    int count[128] = {0};
    CHECK_INT(strlen(s), strlen(out));
    for (int i = 0; s[i] && out[i]; i++) {
        count[(int)s[i]]++;
        count[(int)out[i]]--;
        CHECK(i == 0 || out[i] != out[i - 1]);
    }
    for (int c = 0; c < 128; c++) CHECK_INT(0, count[c]);
    free(out);
}

TEST(possible) {
    const char *texts[] = {"aab", "a", "ab", "aabb", "vvvlo", "bfrbs", "aaabbbccc", "zzzzaaabc", "abbabbaaab"};
    for (int i = 0; i < 9; i++) check_valid(texts[i]);
}

TEST(impossible) {
    CHECK_STR_FREE("", reorganize_string("aaab"));
    CHECK_STR_FREE("", reorganize_string("aa"));
}
