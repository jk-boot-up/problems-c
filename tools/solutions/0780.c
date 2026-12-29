//// h
/* A step goes from (x, y) to (x + y, y) or (x, x + y). Returns whether (tx, ty) can be reached from (sx, sy); all are >= 1. */
bool reaching_points(int sx, int sy, int tx, int ty);
//// v1
bool reaching_points(int sx, int sy, int tx, int ty) {
    if (sx > tx || sy > ty) return false;
    if (sx == tx && sy == ty) return true;
    return reaching_points(sx + sy, sy, tx, ty) || reaching_points(sx, sx + sy, tx, ty);
}
//// v2
bool reaching_points(int sx, int sy, int tx, int ty) {
    while (tx >= sx && ty >= sy) {
        if (tx == sx && ty == sy) return true;
        if (tx > ty) tx -= ty; else ty -= tx;
    }
    return false;
}
//// v3
bool reaching_points(int sx, int sy, int tx, int ty) {
    while (tx > sx && ty > sy) {
        if (tx > ty) tx %= ty; else ty %= tx;
    }
    if (tx == sx) return ty >= sy && (ty - sy) % sx == 0;
    if (ty == sy) return tx >= sx && (tx - sx) % sy == 0;
    return false;
}
//// test
TEST(examples) {
    CHECK(reaching_points(1, 1, 3, 5));
    CHECK(!reaching_points(1, 1, 2, 2));
    CHECK(reaching_points(1, 1, 1, 1));
    CHECK(reaching_points(3, 3, 12, 9));
    CHECK(!reaching_points(9, 5, 12, 8));
    CHECK(reaching_points(1, 2, 999, 2));
}
