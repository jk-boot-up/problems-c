//// h
/*
 * A cinema has n rows with the seats 1 to 10. A family of four needs the seats 2-5, 4-7 or 6-9 of one row. Returns how many
 * families fit; the count reserved seats {row, seat} are taken.
 */
int max_number_of_families(int n, int (*reserved)[2], int count);
//// v1
int max_number_of_families(int n, int (*reserved)[2], int count) {
    int (*seats)[2] = xmalloc((size_t)count * sizeof *seats), families = 2 * n;
    memcpy(seats, reserved, (size_t)count * sizeof *seats);
    qsort(seats, (size_t)count, sizeof *seats, cmp_first);
    for (int i = 0; i < count;) {
        bool left = true, middle = true, right = true;
        for (int row = seats[i][0]; i < count && seats[i][0] == row; i++) {
            int seat = seats[i][1];
            if (seat >= 2 && seat <= 5) left = false;
            if (seat >= 4 && seat <= 7) middle = false;
            if (seat >= 6 && seat <= 9) right = false;
        }
        if (left && right) continue;
        families -= left || right || middle ? 1 : 2;
    }
    free(seats);
    return families;
}
//// v2
int max_number_of_families(int n, int (*reserved)[2], int count) {
    const int left = 0x3c, middle = 0xf0, right = 0x3c0; /* bits 2-5, 4-7 and 6-9 */
    HashMap rows = {0};
    for (int i = 0; i < count; i++) *map_at(&rows, reserved[i][0]) |= 1 << reserved[i][1];
    int families = 2 * (n - rows.size);
    for (MapEntry *e = NULL; (e = map_next(&rows, e));) {
        bool l = (e->value & left) == 0, r = (e->value & right) == 0;
        if (l && r) families += 2;
        else if (l || r || (e->value & middle) == 0) families++;
    }
    map_free(&rows);
    return families;
}
//// test
TEST(examples) {
    CHECK_INT(4, max_number_of_families(3, ROWS(2, {1, 2}, {1, 3}, {1, 8}, {2, 6}, {3, 1}, {3, 10})));
    CHECK_INT(2, max_number_of_families(2, ROWS(2, {2, 1}, {1, 8}, {2, 6})));
    CHECK_INT(4, max_number_of_families(4, ROWS(2, {4, 3}, {1, 4}, {4, 6}, {1, 7})));
    CHECK_INT(1999999999, max_number_of_families(1000000000, ROWS(2, {5, 5})));
}
