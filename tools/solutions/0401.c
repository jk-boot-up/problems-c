//// h
/*
 * A watch shows the hour (0 to 11) with four lamps and the minute with six, in binary. Returns all times, like "3:05", for
 * which this many lamps are on, in any order. The caller frees them.
 */
StrVec read_binary_watch(int turned_on);
//// v1
static const int LAMPS[] = {8, 4, 2, 1, 32, 16, 8, 4, 2, 1}; /* first the hours */

static void choose(int from, int left, int hour, int minute, StrVec *out) {
    if (hour > 11 || minute > 59) return;
    if (left == 0) {
        char time[24];
        snprintf(time, sizeof time, "%d:%02d", hour, minute);
        strvec_push(out, copy_str(time));
        return;
    }
    for (int i = from; i < 10; i++) {
        if (i < 4) choose(i + 1, left - 1, hour + LAMPS[i], minute, out);
        else choose(i + 1, left - 1, hour, minute + LAMPS[i], out);
    }
}

StrVec read_binary_watch(int turned_on) {
    StrVec out = {0};
    choose(0, turned_on, 0, 0, &out);
    return out;
}
//// v2
StrVec read_binary_watch(int turned_on) {
    StrVec out = {0};
    for (unsigned h = 0; h < 12; h++) {
        for (unsigned m = 0; m < 60; m++) {
            if (__builtin_popcount(h) + __builtin_popcount(m) != turned_on) continue;
            char time[24];
            snprintf(time, sizeof time, "%u:%02u", h, m);
            strvec_push(&out, copy_str(time));
        }
    }
    return out;
}
//// sub
with `Integer.bitCount`. => with `__builtin_popcount`.
//// test
TEST(examples) {
    CHECK_STRVEC_ANY("[0:01,0:02,0:04,0:08,0:16,0:32,1:00,2:00,4:00,8:00]", read_binary_watch(1));
    CHECK_STRVEC_ANY("[]", read_binary_watch(9));
    CHECK_STRVEC_ANY("[0:00]", read_binary_watch(0));
    StrVec two = read_binary_watch(2);
    CHECK_INT(44, two.len);
    strvec_free(&two);
}
