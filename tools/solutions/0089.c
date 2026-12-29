//// h
/* Returns all numbers with n bits, starting with 0, in an order in which neighbours differ in exactly one bit. */
Vec gray_code(int n);
//// v1
Vec gray_code(int n) {
    Vec codes = {0};
    vec_push(&codes, 0);
    for (int bit = 1; bit < 1 << n; bit *= 2) {
        for (int i = codes.len - 1; i >= 0; i--) vec_push(&codes, codes.data[i] | bit);
    }
    return codes;
}
//// v2
Vec gray_code(int n) {
    Vec out = {0};
    for (int i = 0; i < 1 << n; i++) vec_push(&out, i ^ (i >> 1));
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC("[0,1,3,2]", gray_code(2));
    CHECK_VEC("[0,1]", gray_code(1));
}

TEST(one_bit_apart) {
    Vec g = gray_code(10);
    bool seen[1024] = {false};
    CHECK_INT(1024, g.len);
    for (int i = 0; i < g.len; i++) {
        int change = g.data[i] ^ g.data[(i + 1) % g.len];
        CHECK(change != 0 && (change & (change - 1)) == 0);
        CHECK(!seen[g.data[i]]);
        seen[g.data[i]] = true;
    }
    vec_free(&g);
}
