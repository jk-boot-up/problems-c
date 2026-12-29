//// h
/* moves consists of U, D, L and R for one step up, down, left or right. Returns whether they lead back to the start. */
bool judge_circle(const char *moves);
//// v1
bool judge_circle(const char *moves) {
    int count[128] = {0};
    for (; *moves; moves++) count[(unsigned char)*moves]++;
    return count['U'] == count['D'] && count['L'] == count['R'];
}
//// v2
bool judge_circle(const char *moves) {
    int x = 0, y = 0;
    for (; *moves; moves++) {
        switch (*moves) {
        case 'U': y++; break;
        case 'D': y--; break;
        case 'R': x++; break;
        default: x--;
        }
    }
    return x == 0 && y == 0;
}
//// test
TEST(examples) {
    CHECK(judge_circle("UD"));
    CHECK(!judge_circle("LL"));
    CHECK(judge_circle("URDL"));
    CHECK(!judge_circle("UDL"));
}
