//// h
/*
 * Gives away all the money; every child gets at least 1 and nobody exactly 4. Returns the largest number of children who can
 * get exactly 8, or -1.
 */
int dist_money(int money, int children);
//// v1
int dist_money(int money, int children) {
    for (int eights = children; eights >= 0; eights--) {
        int rest = money - 8 * eights, others = children - eights;
        if (rest < others || (others == 0 && rest > 0) || (others == 1 && rest == 4)) continue;
        return eights;
    }
    return -1;
}
//// v2
int dist_money(int money, int children) {
    int rest = money - children;
    if (rest < 0) return -1;
    int eights = imin(rest / 7, children);
    rest -= 7 * eights;
    bool too_much = eights == children && rest > 0, four = eights == children - 1 && rest == 3;
    return too_much || four ? eights - 1 : eights;
}
//// test
TEST(examples) {
    CHECK_INT(1, dist_money(20, 3));
    CHECK_INT(2, dist_money(16, 2));
    CHECK_INT(-1, dist_money(2, 3));
    CHECK_INT(1, dist_money(17, 2));
    CHECK_INT(0, dist_money(12, 2));
    CHECK_INT(0, dist_money(3, 3));
}
