//// h
/* Packs the words into fully justified lines of max_width characters. The caller frees the lines. */
StrVec full_justify(char *const *words, int n, int max_width);
//// v1
static void pad(StrBuf *sb, int spaces) {
    while (spaces-- > 0) sb_char(sb, ' ');
}

StrVec full_justify(char *const *words, int n, int max_width) {
    StrVec lines = {0};
    int *spaces = xcalloc((size_t)n, sizeof *spaces); /* spaces after each word */
    int first = 0, letters = 0;
    for (int i = 0; i <= n; i++) {
        int length = i < n ? (int)strlen(words[i]) : 0, count = i - first;
        if (i < n && letters + count + length <= max_width) { /* the word still fits */
            letters += length;
            continue;
        }
        if (i < n) { /* a full line: deal the spaces out one at a time */
            int gaps = imax(1, count - 1);
            for (int k = 0; k < max_width - letters; k++) spaces[first + k % gaps]++;
        } else { /* the last line is left-justified */
            for (int k = first; k < n - 1; k++) spaces[k] = 1;
            spaces[n - 1] = max_width - letters - (count - 1);
        }
        StrBuf line = {0};
        for (int k = first; k < i; k++) {
            sb_str(&line, words[k]);
            pad(&line, spaces[k]);
        }
        strvec_push(&lines, sb_take(&line));
        first = i;
        letters = length;
    }
    free(spaces);
    return lines;
}
//// v2
static void pad(StrBuf *sb, int spaces) {
    while (spaces-- > 0) sb_char(sb, ' ');
}

StrVec full_justify(char *const *words, int n, int max_width) {
    StrVec lines = {0};
    int i = 0;
    while (i < n) {
        int j = i, letters = 0;
        while (j < n && letters + (int)strlen(words[j]) + (j - i) <= max_width) {
            letters += (int)strlen(words[j]);
            j++;
        }
        StrBuf sb = {0};
        int gaps = j - i - 1;
        if (j == n || gaps == 0) {
            for (int k = i; k < j; k++) {
                if (k > i) sb_char(&sb, ' ');
                sb_str(&sb, words[k]);
            }
            pad(&sb, max_width - sb.len);
        } else {
            int spaces = max_width - letters;
            for (int k = i; k < j; k++) {
                sb_str(&sb, words[k]);
                if (k < j - 1) {
                    pad(&sb, spaces / gaps + (k - i < spaces % gaps));
                }
            }
        }
        strvec_push(&lines, sb_take(&sb));
        i = j;
    }
    return lines;
}
//// test
TEST(example1) {
    CHECK_STRVEC("[This    is    an,example  of text,justification.  ]",
                 full_justify(STRS("This", "is", "an", "example", "of", "text", "justification."), 16));
}

TEST(last_line_left_justified) {
    CHECK_STRVEC("[What   must   be,acknowledgment  ,shall be        ]",
                 full_justify(STRS("What", "must", "be", "acknowledgment", "shall", "be"), 16));
}

TEST(single_word) {
    CHECK_STRVEC("[hi   ]", full_justify(STRS("hi"), 5));
}
