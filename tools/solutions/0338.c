//// h
/* Returns how many bits are 1 in each of the numbers 0 to n. The caller frees them. */
Vec count_bits(int n);
//// v1
Vec count_bits(int n) {
    Vec count = {0};
    for (int i = 0; i <= n; i++) {
        int ones = 0;
        for (int x = i; x != 0; x &= x - 1) ones++; /* removes the lowest 1 */
        vec_push(&count, ones);
    }
    return count;
}
//// v2
Vec count_bits(int n) {
    Vec ans = {0};
    vec_push(&ans, 0);
    for (int i = 1; i <= n; i++) vec_push(&ans, ans.data[i >> 1] + (i & 1));
    return ans;
}
//// test
TEST(examples) {
    CHECK_VEC("[0,1,1]", count_bits(2));
    CHECK_VEC("[0,1,1,2,1,2]", count_bits(5));
    CHECK_VEC("[0]", count_bits(0));
}
