//// h
/*
 * Each '*' disappears together with one copy of the smallest letter to its left. Returns the alphabetically first string
 * that can be left. The caller frees it.
 */
char *clear_stars(const char *s);
//// v1
char *clear_stars(const char *s) {
    char *text = copy_str(s);
    int size = 0;
    for (int i = 0; text[i]; i++) {
        if (text[i] != '*') continue;
        int best = -1;
        for (int j = i - 1; j >= 0; j--) {
            if (text[j] != '*' && (best < 0 || text[j] < text[best])) best = j;
        }
        text[best] = '*';
    }
    for (int i = 0; text[i]; i++) {
        if (text[i] != '*') text[size++] = text[i];
    }
    text[size] = '\0';
    return text;
}
//// v2
char *clear_stars(const char *s) {
    char *text = copy_str(s);
    Vec places[26] = {{0}}; /* a stack of indices for each letter */
    int size = 0;
    for (int i = 0; text[i]; i++) {
        if (text[i] != '*') {
            vec_push(&places[text[i] - 'a'], i);
            continue;
        }
        int smallest = 0;
        while (places[smallest].len == 0) smallest++;
        text[vec_pop(&places[smallest])] = '*';
    }
    for (int i = 0; text[i]; i++) {
        if (text[i] != '*') text[size++] = text[i];
    }
    text[size] = '\0';
    for (int i = 0; i < 26; i++) vec_free(&places[i]);
    return text;
}
//// sub
the character array. => the changed copy of the string.
//// test
TEST(examples) {
    CHECK_STR_FREE("aab", clear_stars("aaba*"));
    CHECK_STR_FREE("abc", clear_stars("abc"));
    CHECK_STR_FREE("", clear_stars("de**"));
    CHECK_STR_FREE("bcd", clear_stars("bacda**"));
}
