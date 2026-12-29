//// h
/*
 * s consists of parentheses; those with '0' in locked may be turned around. Returns whether all can be matched. Both strings
 * have the same length.
 */
bool can_be_valid(const char *s, const char *locked);
//// v1
bool can_be_valid(const char *s, const char *locked) {
    Vec open = {0}, loose = {0}; /* indices of the locked opening and of the changeable parentheses */
    bool valid = strlen(s) % 2 == 0;
    for (int i = 0; s[i] && valid; i++) {
        if (locked[i] == '0') vec_push(&loose, i);
        else if (s[i] == '(') vec_push(&open, i);
        else if (open.len > 0) vec_pop(&open);
        else if (loose.len > 0) vec_pop(&loose);
        else valid = false;
    }
    while (open.len > 0 && loose.len > 0 && vec_top(&open) < vec_top(&loose)) {
        vec_pop(&open);
        vec_pop(&loose);
    }
    valid = valid && open.len == 0;
    vec_free(&open);
    vec_free(&loose);
    return valid;
}
//// v2
bool can_be_valid(const char *s, const char *locked) {
    if (strlen(s) % 2 == 1) return false;
    int low = 0, high = 0;
    for (int i = 0; s[i]; i++) {
        bool loose = locked[i] == '0', open = s[i] == '(';
        low += open && !loose ? 1 : -1;
        high += open || loose ? 1 : -1;
        if (high < 0) return false;
        if (low < 0) low += 2;
    }
    return low == 0;
}
//// test
TEST(examples) {
    CHECK(can_be_valid("))()))", "010100"));
    CHECK(can_be_valid("()()", "0000"));
    CHECK(!can_be_valid(")", "0"));
    CHECK(can_be_valid("(((())(((())", "111111010111"));
    CHECK(!can_be_valid("))", "11"));
    CHECK(!can_be_valid("((", "11"));
}
