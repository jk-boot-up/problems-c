//// h
/* Sets out[i] to whether kid i has the most candies (or as many) after getting all the extra ones. */
void kids_with_candies(const int *candies, int n, int extra_candies, bool *out);
//// v1
void kids_with_candies(const int *candies, int n, int extra_candies, bool *out) {
    for (int i = 0; i < n; i++) {
        out[i] = true;
        for (int j = 0; j < n; j++) {
            if (candies[j] > candies[i] + extra_candies) out[i] = false;
        }
    }
}
//// v2
void kids_with_candies(const int *candies, int n, int extra_candies, bool *out) {
    int max = 0;
    for (int i = 0; i < n; i++) max = imax(max, candies[i]);
    for (int i = 0; i < n; i++) out[i] = candies[i] + extra_candies >= max;
}
//// test
TEST(examples) {
    bool out[5], first[] = {true, true, true, false, true}, second[] = {true, false, false, false, false};
    kids_with_candies(INTS(2, 3, 5, 1, 3), 3, out);
    for (int i = 0; i < 5; i++) CHECK_INT(first[i], out[i]);
    kids_with_candies(INTS(4, 2, 1, 1, 2), 1, out);
    for (int i = 0; i < 5; i++) CHECK_INT(second[i], out[i]);
}
