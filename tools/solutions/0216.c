//// h
/* Returns all sets of k different digits from 1 to 9 with the sum n; each set and the sets are in ascending order. */
Vec2 combination_sum3(int k, int n);
//// v1
Vec2 combination_sum3(int k, int n) {
    Vec2 out = {0};
    for (int mask = 511; mask > 0; mask--) { /* the highest of the 9 bits stands for the digit 1 */
        Vec digits = {0};
        int sum = 0;
        for (int digit = 1; digit <= 9; digit++) {
            if ((mask >> (9 - digit) & 1) == 0) continue;
            vec_push(&digits, digit);
            sum += digit;
        }
        if (digits.len == k && sum == n) vec2_push(&out, digits);
        else vec_free(&digits);
    }
    return out;
}
//// v2
static void extend(int start, int k, int left, Vec *path, Vec2 *out) {
    if (path->len == k) {
        if (left == 0) vec2_push(out, vec_copy(path->data, path->len));
        return;
    }
    for (int d = start; d <= 9 && d <= left; d++) {
        vec_push(path, d);
        extend(d + 1, k, left - d, path, out);
        vec_pop(path);
    }
}

Vec2 combination_sum3(int k, int n) {
    Vec path = {0};
    Vec2 out = {0};
    extend(1, k, n, &path, &out);
    vec_free(&path);
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC2("[[1,2,4]]", combination_sum3(3, 7));
    CHECK_VEC2("[[1,2,6],[1,3,5],[2,3,4]]", combination_sum3(3, 9));
    CHECK_VEC2("[]", combination_sum3(4, 1));
    CHECK_VEC2("[[1,2,3,4,5,6,7,8,9]]", combination_sum3(9, 45));
}
