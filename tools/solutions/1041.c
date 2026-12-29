//// h
/*
 * A robot repeats the instructions forever: 'G' is a step, 'L' and 'R' are quarter turns. Returns whether it always stays
 * within some circle.
 */
bool is_robot_bounded(const char *instructions);
//// v1
bool is_robot_bounded(const char *instructions) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    int x = 0, y = 0, d = 0;
    for (int round = 0; round < 4; round++) {
        for (const char *c = instructions; *c; c++) {
            if (*c == 'L') d = (d + 3) % 4;
            if (*c == 'R') d = (d + 1) % 4;
            if (*c != 'G') continue;
            x += DIRS[d][0];
            y += DIRS[d][1];
        }
    }
    return x == 0 && y == 0;
}
//// v2
bool is_robot_bounded(const char *instructions) {
    int x = 0, y = 0, dx = 0, dy = 1;
    for (const char *c = instructions; *c; c++) {
        if (*c == 'G') {
            x += dx;
            y += dy;
        } else {
            int turn = *c == 'L' ? 1 : -1, old = dx;
            dx = -dy * turn;
            dy = old * turn;
        }
    }
    return (x == 0 && y == 0) || dy != 1; /* back at the start, or with another direction */
}
//// test
TEST(examples) {
    CHECK(is_robot_bounded("GGLLGG"));
    CHECK(!is_robot_bounded("GG"));
    CHECK(is_robot_bounded("GL"));
    CHECK(!is_robot_bounded("GLRG"));
    CHECK(!is_robot_bounded("GLGLGGLGL"));
}
