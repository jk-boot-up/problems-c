//// h
/* Returns every text the digits (2 to 9) can stand for on a phone keypad. The caller frees them. */
StrVec letter_combinations(const char *digits);
//// v1
static const char *const KEYS[] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

StrVec letter_combinations(const char *digits) {
    StrVec partial = {0};
    if (*digits == '\0') return partial;
    strvec_push(&partial, copy_str(""));
    for (int length = 0; digits[length]; length++) {
        StrVec next = {0};
        for (int i = 0; i < partial.len; i++) {
            for (const char *c = KEYS[digits[length] - '0']; *c; c++) {
                char *longer = xmalloc((size_t)length + 2);
                memcpy(longer, partial.data[i], (size_t)length);
                longer[length] = *c;
                longer[length + 1] = '\0';
                strvec_push(&next, longer);
            }
        }
        strvec_free(&partial);
        partial = next;
    }
    return partial;
}
//// v2
static const char *const KEYS[] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

static void backtrack(const char *digits, int i, char *text, StrVec *out) {
    if (digits[i] == '\0') {
        strvec_push(out, copy_mem(text, i));
        return;
    }
    for (const char *c = KEYS[digits[i] - '0']; *c; c++) {
        text[i] = *c; /* overwrites the previous choice, so there is nothing to undo */
        backtrack(digits, i + 1, text, out);
    }
}

StrVec letter_combinations(const char *digits) {
    StrVec out = {0};
    char *text = xmalloc(strlen(digits) + 1);
    if (*digits) backtrack(digits, 0, text, &out);
    free(text);
    return out;
}
//// test
TEST(two_digits) {
    CHECK_STRVEC("[ad,ae,af,bd,be,bf,cd,ce,cf]", letter_combinations("23"));
}

TEST(empty) {
    CHECK_STRVEC("[]", letter_combinations(""));
}

TEST(four_letter_key) {
    CHECK_STRVEC("[p,q,r,s]", letter_combinations("7"));
}
