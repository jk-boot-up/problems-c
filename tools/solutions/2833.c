//// h
/* 'L' and 'R' are steps to the left and right, '_' can be either. Returns the largest possible distance from the start. */
int furthest_distance_from_origin(const char *moves);
//// v1
/* Returns the distance if each '_' is this step. */
static int walk(const char *moves, int blank) {
    int position = 0;
    for (; *moves; moves++) position += *moves == 'R' ? 1 : *moves == 'L' ? -1 : blank;
    return abs(position);
}

int furthest_distance_from_origin(const char *moves) { return imax(walk(moves, 1), walk(moves, -1)); }
//// v2
int furthest_distance_from_origin(const char *moves) {
    int position = 0, blanks = 0;
    for (; *moves; moves++) {
        if (*moves == 'R') position++;
        else if (*moves == 'L') position--;
        else blanks++;
    }
    return abs(position) + blanks;
}
//// test
TEST(examples) {
    CHECK_INT(3, furthest_distance_from_origin("L_RL__R"));
    CHECK_INT(5, furthest_distance_from_origin("_R__LL_"));
    CHECK_INT(7, furthest_distance_from_origin("_______"));
}
