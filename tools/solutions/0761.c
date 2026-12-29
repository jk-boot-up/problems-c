//// h
/*
 * A binary string is special if it has as many zeros as ones and no prefix with more zeros. In the special string s, two
 * neighbouring special substrings can be swapped any number of times. Returns the string that is largest as text. The caller
 * frees it.
 */
char *make_largest_special(const char *s);
//// v1
static bool special(const char *begin, const char *end) {
    int open = 0;
    for (; begin < end && open >= 0; begin++) open += *begin == '1' ? 1 : -1;
    return open == 0;
}

char *make_largest_special(const char *s) {
    int n = (int)strlen(s), best = 0;
    StrMap seen = {0};
    StrVec todo = {0}; /* all strings found so far, also the queue */
    smap_add(&seen, s);
    strvec_push(&todo, copy_str(s));
    for (int head = 0; head < todo.len; head++) {
        const char *t = todo.data[head];
        if (strcmp(t, todo.data[best]) > 0) best = head;
        for (int i = 0; i < n; i++) {
            for (int j = i + 2; j < n; j += 2) {
                if (!special(t + i, t + j)) continue;
                for (int k = j + 2; k <= n; k += 2) {
                    if (!special(t + j, t + k)) continue;
                    StrBuf next = {0};
                    sb_mem(&next, t, i);
                    sb_mem(&next, t + j, k - j);
                    sb_mem(&next, t + i, j - i);
                    sb_str(&next, t + k);
                    char *text = sb_take(&next);
                    if (smap_add(&seen, text)) strvec_push(&todo, text); else free(text);
                }
            }
        }
    }
    char *result = copy_str(todo.data[best]);
    smap_free(&seen);
    strvec_free(&todo);
    return result;
}
//// v2
static int cmp_descending(const void *a, const void *b) { return strcmp(*(char *const *)b, *(char *const *)a); }

/* Returns the largest string for the part from begin up to, but not including, end. */
static char *largest(const char *begin, const char *end) {
    StrVec blocks = {0};
    int open = 0;
    for (const char *c = begin, *start = begin; c < end; c++) {
        open += *c == '1' ? 1 : -1;
        if (open > 0) continue;
        char *inside = largest(start + 1, c);
        StrBuf block = {0};
        sb_char(&block, '1');
        sb_str(&block, inside);
        sb_char(&block, '0');
        strvec_push(&blocks, sb_take(&block));
        free(inside);
        start = c + 1;
    }
    if (blocks.len > 1) qsort(blocks.data, (size_t)blocks.len, sizeof *blocks.data, cmp_descending);
    StrBuf out = {0};
    for (int i = 0; i < blocks.len; i++) sb_str(&out, blocks.data[i]);
    strvec_free(&blocks);
    return sb_take(&out);
}

char *make_largest_special(const char *s) { return largest(s, s + strlen(s)); }
//// test
TEST(examples) {
    CHECK_STR_FREE("11100100", make_largest_special("11011000"));
    CHECK_STR_FREE("10", make_largest_special("10"));
    CHECK_STR_FREE("110010", make_largest_special("101100"));
    CHECK_STR_FREE("1110010010", make_largest_special("1011011000"));
}
