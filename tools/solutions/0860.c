//// h
/* Each customer buys a lemonade for 5 with a bill of 5, 10 or 20. Returns whether all can get their change. */
bool lemonade_change(const int *bills, int n);
//// v1
static bool serve(const int *bills, int n, int fives, int tens) {
    if (fives < 0 || tens < 0) return false;
    if (n == 0) return true;
    if (*bills == 5) return serve(bills + 1, n - 1, fives + 1, tens);
    if (*bills == 10) return serve(bills + 1, n - 1, fives - 1, tens + 1);
    return serve(bills + 1, n - 1, fives - 1, tens - 1) || serve(bills + 1, n - 1, fives - 3, tens);
}

bool lemonade_change(const int *bills, int n) {
    return serve(bills, n, 0, 0);
}
//// v2
bool lemonade_change(const int *bills, int n) {
    int fives = 0, tens = 0;
    for (int i = 0; i < n; i++) {
        if (bills[i] == 5) {
            fives++;
        } else if (bills[i] == 10) {
            tens++;
            fives--;
        } else if (tens > 0) {
            tens--;
            fives--;
        } else {
            fives -= 3;
        }
        if (fives < 0) return false;
    }
    return true;
}
//// test
TEST(examples) {
    CHECK(lemonade_change(INTS(5, 5, 5, 10, 20)));
    CHECK(!lemonade_change(INTS(5, 5, 10, 10, 20)));
    CHECK(!lemonade_change(INTS(10)));
    CHECK(lemonade_change(INTS(5, 5, 5, 20)));
}
