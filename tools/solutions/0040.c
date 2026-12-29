//// h
/* Returns every different combination of candidates, each used at most once, that adds up to target. The caller frees them. */
Vec2 combination_sum2(const int *candidates, int n, int target);
//// v1
/* Writes the values as text, so that a combination can be a key. The caller frees it. */
static char *key_of(const Vec *values) {
    StrBuf text = {0};
    for (int i = 0; i < values->len; i++) {
        sb_int(&text, values->data[i]);
        sb_char(&text, ',');
    }
    return sb_take(&text);
}

static void choose(const int *a, int n, int i, int left, Vec *chosen, StrMap *seen, Vec2 *out) {
    if (left == 0) {
        char *key = key_of(chosen);
        if (smap_add(seen, key)) vec2_push(out, vec_copy(chosen->data, chosen->len));
        free(key);
        return;
    }
    if (i == n || left < 0) return;
    vec_push(chosen, a[i]);
    choose(a, n, i + 1, left - a[i], chosen, seen, out);
    vec_pop(chosen);
    choose(a, n, i + 1, left, chosen, seen, out);
}

Vec2 combination_sum2(const int *candidates, int n, int target) {
    int *sorted = copy_ints(candidates, n);
    sort_ints(sorted, n);
    Vec2 out = {0};
    Vec chosen = {0};
    StrMap seen = {0};
    choose(sorted, n, 0, target, &chosen, &seen, &out);
    smap_free(&seen);
    vec_free(&chosen);
    free(sorted);
    return out;
}
//// v2
static void backtrack(const int *c, int n, int start, int remaining, Vec *path, Vec2 *out) {
    if (remaining == 0) {
        vec2_push(out, vec_copy(path->data, path->len));
        return;
    }
    for (int i = start; i < n && c[i] <= remaining; i++) {
        if (i > start && c[i] == c[i - 1]) continue; /* the same combinations again */
        vec_push(path, c[i]);
        backtrack(c, n, i + 1, remaining - c[i], path, out);
        vec_pop(path);
    }
}

Vec2 combination_sum2(const int *candidates, int n, int target) {
    int *c = copy_ints(candidates, n);
    sort_ints(c, n);
    Vec2 out = {0};
    Vec path = {0};
    backtrack(c, n, 0, target, &path, &out);
    vec_free(&path);
    free(c);
    return out;
}
//// test
TEST(example1) {
    CHECK_VEC2("[[1,1,6],[1,2,5],[1,7],[2,6]]", combination_sum2(INTS(10, 1, 2, 7, 6, 1, 5), 8));
}

TEST(example2) {
    CHECK_VEC2("[[1,2,2],[5]]", combination_sum2(INTS(2, 5, 2, 1, 2), 5));
}
