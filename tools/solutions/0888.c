//// h
/*
 * Alice has m boxes of candies, Bob n. Writes the sizes of a box of Alice and one of Bob to out so that both have equally
 * many candies after exchanging them. There is always such a pair.
 */
void fair_candy_swap(const int *alice_sizes, int m, const int *bob_sizes, int n, int out[2]);
//// v1
void fair_candy_swap(const int *alice_sizes, int m, const int *bob_sizes, int n, int out[2]) {
    int difference = 0;
    for (int i = 0; i < m; i++) difference -= alice_sizes[i];
    for (int j = 0; j < n; j++) difference += bob_sizes[j];
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (2 * (bob_sizes[j] - alice_sizes[i]) != difference) continue;
            out[0] = alice_sizes[i];
            out[1] = bob_sizes[j];
            return;
        }
    }
}
//// v2
void fair_candy_swap(const int *alice_sizes, int m, const int *bob_sizes, int n, int out[2]) {
    int difference = 0;
    HashMap bob = {0};
    for (int i = 0; i < m; i++) difference -= alice_sizes[i];
    for (int j = 0; j < n; j++) {
        difference += bob_sizes[j];
        map_add(&bob, bob_sizes[j]);
    }
    for (int i = 0; i < m; i++) {
        int partner = alice_sizes[i] + difference / 2;
        if (!map_has(&bob, partner)) continue;
        out[0] = alice_sizes[i];
        out[1] = partner;
        break;
    }
    map_free(&bob);
}
//// test
TEST(examples) {
    int out[2];
    fair_candy_swap(INTS(1, 1), INTS(2, 2), out);
    CHECK_ARR(out, 2, 1, 2);
    fair_candy_swap(INTS(1, 2), INTS(2, 3), out);
    CHECK_ARR(out, 2, 1, 2);
    fair_candy_swap(INTS(2), INTS(1, 3), out);
    CHECK_ARR(out, 2, 2, 3);
    fair_candy_swap(INTS(1, 2, 5), INTS(2, 4), out);
    CHECK_ARR(out, 2, 5, 4);
}
