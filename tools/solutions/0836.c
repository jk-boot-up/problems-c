//// h
/* A rectangle is {left, bottom, right, top}. Returns whether both have a common area larger than 0. */
bool is_rectangle_overlap(const int rec1[4], const int rec2[4]);
//// v1
bool is_rectangle_overlap(const int rec1[4], const int rec2[4]) {
    int left = imax(rec1[0], rec2[0]), right = imin(rec1[2], rec2[2]);
    int bottom = imax(rec1[1], rec2[1]), top = imin(rec1[3], rec2[3]);
    return left < right && bottom < top;
}
//// v2
bool is_rectangle_overlap(const int rec1[4], const int rec2[4]) {
    return rec1[0] < rec2[2] && rec2[0] < rec1[2] && rec1[1] < rec2[3] && rec2[1] < rec1[3];
}
//// test
TEST(examples) {
    CHECK(is_rectangle_overlap((int[]){0, 0, 2, 2}, (int[]){1, 1, 3, 3}));
    CHECK(!is_rectangle_overlap((int[]){0, 0, 1, 1}, (int[]){1, 0, 2, 1}));
    CHECK(!is_rectangle_overlap((int[]){0, 0, 1, 1}, (int[]){2, 2, 3, 3}));
    CHECK(is_rectangle_overlap((int[]){-1000000000, -1000000000, 1000000000, 1000000000}, (int[]){0, 0, 1, 1}));
    CHECK(!is_rectangle_overlap((int[]){0, 0, 5, 1}, (int[]){1, 2, 3, 4}));
}
