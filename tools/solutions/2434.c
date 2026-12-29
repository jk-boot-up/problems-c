//// h
/*
 * A robot takes letters from the front of s and puts them on a stack, or writes the top letter on paper. Returns the
 * smallest text it can write; the caller frees it.
 */
char *robot_with_string(const char *s);
//// v1
char *robot_with_string(const char *s) {
    StrBuf stack = {0}, paper = {0};
    for (; *s; s++) {
        sb_char(&stack, *s);
        char min = 'z';
        for (const char *rest = s + 1; *rest; rest++) {
            if (*rest < min) min = *rest;
        }
        while (stack.len > 0 && stack.data[stack.len - 1] <= min) sb_char(&paper, stack.data[--stack.len]);
    }
    free(stack.data);
    return sb_take(&paper);
}
//// v2
char *robot_with_string(const char *s) {
    int left[27] = {0}, min = 0;
    left[26] = 1; /* stops the search for min at the end */
    for (const char *c = s; *c; c++) left[*c - 'a']++;
    StrBuf stack = {0}, paper = {0};
    for (; *s; s++) {
        sb_char(&stack, *s);
        left[*s - 'a']--;
        while (left[min] == 0) min++;
        while (stack.len > 0 && stack.data[stack.len - 1] - 'a' <= min) sb_char(&paper, stack.data[--stack.len]);
    }
    free(stack.data);
    return sb_take(&paper);
}
//// test
TEST(examples) {
    CHECK_STR_FREE("azz", robot_with_string("zza"));
    CHECK_STR_FREE("abc", robot_with_string("bac"));
    CHECK_STR_FREE("addb", robot_with_string("bdda"));
    CHECK_STR_FREE("a", robot_with_string("a"));
}
