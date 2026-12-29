//// h
/* The n words are all different. Returns all pairs [i, j], in any order, for which words[i] + words[j] is a palindrome. */
Vec2 palindrome_pairs(char *const *words, int n);
//// v1
static bool palindrome(const char *a, const char *b) {
    int left = (int)strlen(a), n = left + (int)strlen(b);
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        char x = i < left ? a[i] : b[i - left], y = j < left ? a[j] : b[j - left];
        if (x != y) return false;
    }
    return true;
}

Vec2 palindrome_pairs(char *const *words, int n) {
    Vec2 out = {0};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j && palindrome(words[i], words[j])) vec2_push(&out, vec_copy((int[]){i, j}, 2));
        }
    }
    return out;
}
//// v2
/* Returns whether the letters from i to j are a palindrome. */
static bool palindrome(const char *s, int i, int j) {
    while (i < j) {
        if (s[i++] != s[j--]) return false;
    }
    return true;
}

Vec2 palindrome_pairs(char *const *words, int n) {
    StrMap reversed = {0}; /* reversed word -> index */
    Vec2 out = {0};
    for (int w = 0; w < n; w++) {
        char *text = copy_str(words[w]);
        for (int i = 0, j = (int)strlen(text) - 1; i < j; i++, j--) {
            char t = text[i];
            text[i] = text[j];
            text[j] = t;
        }
        smap_put(&reversed, text, w);
        free(text);
    }
    for (int w = 0; w < n; w++) {
        const char *word = words[w];
        char *left = copy_str(word); /* is cut off behind the left part */
        int length = (int)strlen(word);
        for (int cut = 0; cut <= length; cut++) {
            if (palindrome(word, 0, cut - 1)) {
                int other = (int)smap_get(&reversed, word + cut, w);
                if (other != w) vec2_push(&out, vec_copy((int[]){other, w}, 2));
            }
            if (cut < length && palindrome(word, cut, length - 1)) {
                left[cut] = '\0';
                int other = (int)smap_get(&reversed, left, w);
                if (other != w) vec2_push(&out, vec_copy((int[]){w, other}, 2));
                left[cut] = word[cut];
            }
        }
        free(left);
    }
    smap_free(&reversed);
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC2_ANY("[[0,1],[1,0],[2,4],[3,2]]", palindrome_pairs(STRS("abcd", "dcba", "lls", "s", "sssll")));
    CHECK_VEC2_ANY("[[0,1],[1,0]]", palindrome_pairs(STRS("bat", "tab", "cat")));
    CHECK_VEC2_ANY("[[0,1],[1,0]]", palindrome_pairs(STRS("a", "")));
    CHECK_VEC2_ANY("[]", palindrome_pairs(STRS("abc", "abd")));
}
