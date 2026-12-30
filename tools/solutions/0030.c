//// h
/* Returns, in increasing order, every index where all the words (of equal length) appear back to back. The caller frees it. */
Vec find_substring(const char *s, char *const *words, int k);
//// v1
Vec find_substring(const char *s, char *const *words, int k) {
    Vec out = {0};
    int len = (int)strlen(words[0]), n = (int)strlen(s);
    StrMap need = {0};
    for (int i = 0; i < k; i++) ++*smap_at(&need, words[i]);
    for (int i = 0; i + k * len <= n; i++) {
        StrMap seen = {0};
        int j = 0;
        for (; j < k; j++) {
            char *w = copy_mem(s + i + j * len, len);
            bool extra = ++*smap_at(&seen, w) > smap_get(&need, w, 0);
            free(w);
            if (extra) break;
        }
        if (j == k) vec_push(&out, i);
        smap_free(&seen);
    }
    smap_free(&need);
    return out;
}
//// v2
Vec find_substring(const char *s, char *const *words, int k) {
    Vec out = {0};
    int len = (int)strlen(words[0]), n = (int)strlen(s);
    StrMap need = {0};
    for (int i = 0; i < k; i++) ++*smap_at(&need, words[i]);
    char *w = xmalloc((size_t)len + 1);
    w[len] = '\0';
    for (int offset = 0; offset < len; offset++) {
        StrMap have = {0};
        int left = offset, count = 0;
        for (int right = offset; right + len <= n; right += len) {
            memcpy(w, s + right, (size_t)len);
            long long wanted = smap_get(&need, w, 0);
            if (wanted == 0) { /* not one of the words: start again after it */
                smap_free(&have);
                count = 0;
                left = right + len;
                continue;
            }
            long long now = ++*smap_at(&have, w);
            count++;
            bool full = now <= wanted && count == k;
            if (full) vec_push(&out, left);
            while (now > wanted || full) { /* drop words from the left */
                full = false;
                char *first = copy_mem(s + left, len);
                --*smap_at(&have, first);
                if (strcmp(first, w) == 0) now--;
                free(first);
                left += len;
                count--;
            }
        }
        smap_free(&have);
    }
    free(w);
    smap_free(&need);
    sort_ints(out.data, out.len);
    return out;
}
//// test
TEST(example1) {
    CHECK_VEC("[0,9]", find_substring("barfoothefoobarman", STRS("foo", "bar")));
}

TEST(duplicate_words_no_match) {
    CHECK_VEC("[]", find_substring("wordgoodgoodgoodbestword", STRS("word", "good", "best", "word")));
}

TEST(overlapping_matches) {
    CHECK_VEC("[6,9,12]", find_substring("barfoofoobarthefoobarman", STRS("bar", "foo", "the")));
}

TEST(repeated_word) {
    CHECK_VEC("[8]", find_substring("wordgoodgoodgoodbestword", STRS("word", "good", "best", "good")));
}
