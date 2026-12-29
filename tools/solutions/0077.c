//// h
/* Returns every way to choose k of the numbers 1 to n. The caller frees them. */
Vec2 combine(int n, int k);
//// v1
Vec2 combine(int n, int k) {
    Vec2 out = {0};
    for (int mask = (1 << n) - 1; mask >= 0; mask--) { /* the highest bit stands for 1, the lowest one for n */
        Vec chosen = {0};
        for (int x = 1; x <= n; x++) {
            if (mask >> (n - x) & 1) vec_push(&chosen, x);
        }
        if (chosen.len == k) vec2_push(&out, chosen);
        else vec_free(&chosen);
    }
    return out;
}
//// v2
static void backtrack(int n, int k, int start, Vec *path, Vec2 *out) {
    if (path->len == k) {
        vec2_push(out, vec_copy(path->data, k));
        return;
    }
    for (int i = start; i <= n - (k - path->len) + 1; i++) { /* leave enough numbers for the rest */
        vec_push(path, i);
        backtrack(n, k, i + 1, path, out);
        vec_pop(path);
    }
}

Vec2 combine(int n, int k) {
    Vec2 out = {0};
    Vec path = {0};
    backtrack(n, k, 1, &path, &out);
    vec_free(&path);
    return out;
}
//// test
TEST(four_choose_two) {
    CHECK_VEC2("[[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]", combine(4, 2));
}

TEST(choose_all) {
    CHECK_VEC2("[[1,2,3]]", combine(3, 3));
}

TEST(count) {
    Vec2 out = combine(20, 10);
    CHECK_INT(184756, out.len);
    vec2_free(&out);
}
