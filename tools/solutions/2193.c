//// h
/*
 * A move swaps two neighbouring letters. Returns the fewest moves to make a palindrome of s, whose letters allow it. All are
 * small letters.
 */
int min_moves_to_make_palindrome(const char *s);
//// v1
int min_moves_to_make_palindrome(const char *s) {
    char *text = copy_str(s);
    int from = 0, last = (int)strlen(s) - 1, moves = 0; /* the part that is left */
    for (; from < last; from++) {
        int partner = last;
        while (text[partner] != text[from]) partner--;
        if (partner == from) {
            moves += (last - from) / 2;
            continue;
        }
        moves += last - partner;
        memmove(text + partner, text + partner + 1, (size_t)(last - partner));
        last--;
    }
    free(text);
    return moves;
}
//// v2
int min_moves_to_make_palindrome(const char *s) {
    int n = (int)strlen(s), place = 0, moves = 0, first[26] = {0};
    Vec at[26] = {{0}}; /* indices of each letter; the ones from first on have no target yet */
    for (int i = 0; i < n; i++) vec_push(&at[s[i] - 'a'], i);
    int *target = xmalloc((size_t)n * sizeof *target), *tree = xcalloc((size_t)n + 1, sizeof *tree);
    for (int i = 0; i < n; i++) target[i] = -1;
    for (int i = 0; i < n; i++) {
        if (target[i] >= 0) continue;
        int c = s[i] - 'a';
        if (++first[c] == at[c].len) {
            target[i] = n / 2;
        } else {
            target[i] = place;
            target[vec_pop(&at[c])] = n - 1 - place++;
        }
    }
    for (int i = 0; i < n; i++) {
        moves += i; /* all earlier ones, minus those with a smaller target */
        for (int k = target[i] + 1; k > 0; k &= k - 1) moves -= tree[k];
        for (int k = target[i] + 1; k <= n; k += k & -k) tree[k]++;
    }
    for (int c = 0; c < 26; c++) vec_free(&at[c]);
    free(target);
    free(tree);
    return moves;
}
//// test
TEST(examples) {
    CHECK_INT(2, min_moves_to_make_palindrome("aabb"));
    CHECK_INT(2, min_moves_to_make_palindrome("letelt"));
    CHECK_INT(0, min_moves_to_make_palindrome("a"));
    CHECK_INT(4, min_moves_to_make_palindrome("caabb"));
    CHECK_INT(1, min_moves_to_make_palindrome("aab"));
}
