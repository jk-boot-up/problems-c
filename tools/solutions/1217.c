//// h
/*
 * Moving a chip by 2 is free, moving it by 1 costs 1. position holds the places of the n chips. Returns the lowest cost to
 * bring all chips to one place.
 */
int min_cost_to_move_chips(const int *position, int n);
//// v1
int min_cost_to_move_chips(const int *position, int n) {
    int best = n;
    for (int i = 0; i < n; i++) {
        int cost = 0;
        for (int j = 0; j < n; j++) cost += abs(position[j] - position[i]) % 2;
        best = imin(best, cost);
    }
    return best;
}
//// v2
int min_cost_to_move_chips(const int *position, int n) {
    int odd = 0;
    for (int i = 0; i < n; i++) odd += position[i] % 2;
    return imin(odd, n - odd);
}
//// test
TEST(examples) {
    CHECK_INT(1, min_cost_to_move_chips(INTS(1, 2, 3)));
    CHECK_INT(2, min_cost_to_move_chips(INTS(2, 2, 2, 3, 3)));
    CHECK_INT(1, min_cost_to_move_chips(INTS(1, 1000000000)));
    CHECK_INT(0, min_cost_to_move_chips(INTS(4, 8)));
}
