//// h
/*
 * A lock with four digits shows "0000"; one move turns one digit by one step, and 9 is next to 0. Returns the fewest moves
 * to the target without ever showing one of the n deadends, or -1.
 */
int open_lock(char *const *deadends, int n, const char *target);
//// v1
int open_lock(char *const *deadends, int n, const char *target) {
    StrMap seen = {0}; /* a deadend counts as seen, so it is never entered */
    StrVec queue = {0};
    for (int i = 0; i < n; i++) smap_add(&seen, deadends[i]);
    if (smap_add(&seen, "0000")) strvec_push(&queue, copy_str("0000"));
    int result = -1;
    for (int head = 0, moves = 0; head < queue.len && result < 0; moves++) {
        for (int level_end = queue.len; head < level_end && result < 0; head++) {
            if (strcmp(queue.data[head], target) == 0) result = moves;
            char lock[5];
            strcpy(lock, queue.data[head]);
            for (int w = 0; w < 4; w++) {
                char original = lock[w];
                for (int step = 1; step <= 9; step += 8) { /* 9 steps forward are one step back */
                    lock[w] = (char)('0' + (original - '0' + step) % 10);
                    if (smap_add(&seen, lock)) strvec_push(&queue, copy_str(lock));
                }
                lock[w] = original;
            }
        }
    }
    smap_free(&seen);
    strvec_free(&queue);
    return result;
}
//// v2
/* Stores the locks one turn away from near in next, except closed ones. Returns true if one of them is in far. */
static bool turn(const StrMap *near, const StrMap *far, StrMap *closed, StrMap *next) {
    for (MapEntry *e = smap_next(near, NULL); e; e = smap_next(near, e)) smap_add(closed, e->str);
    for (MapEntry *e = smap_next(near, NULL); e; e = smap_next(near, e)) {
        for (int w = 0; w < 4; w++) {
            for (int step = 1; step <= 9; step += 8) { /* 9 steps forward are one step back */
                char lock[5];
                strcpy(lock, e->str);
                lock[w] = (char)('0' + (lock[w] - '0' + step) % 10);
                if (smap_has(far, lock)) return true;
                if (!smap_has(closed, lock)) smap_add(next, lock);
            }
        }
    }
    return false;
}

int open_lock(char *const *deadends, int n, const char *target) {
    StrMap closed = {0}, near = {0}, far = {0};
    for (int i = 0; i < n; i++) smap_add(&closed, deadends[i]);
    int result = strcmp(target, "0000") == 0 ? 0 : -1;
    if (smap_has(&closed, "0000") || smap_has(&closed, target)) {
        result = -1;
    } else if (result < 0) {
        smap_add(&near, "0000");
        smap_add(&far, target);
    }
    for (int turns = 1; near.map.size > 0 && far.map.size > 0 && result < 0; turns++) {
        if (near.map.size > far.map.size) { /* go on from the smaller side */
            StrMap t = near;
            near = far;
            far = t;
        }
        StrMap next = {0};
        if (turn(&near, &far, &closed, &next)) result = turns;
        smap_free(&near);
        near = next;
    }
    smap_free(&closed);
    smap_free(&near);
    smap_free(&far);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(6, open_lock(STRS("0201", "0101", "0102", "1212", "2002"), "0202"));
    CHECK_INT(1, open_lock(STRS("8888"), "0009"));
    CHECK_INT(-1, open_lock(STRS("8887", "8889", "8878", "8898", "8788", "8988", "7888", "9888"), "8888"));
    CHECK_INT(-1, open_lock(STRS("0000"), "8888"));
    CHECK_INT(0, open_lock(STRS("1111"), "0000"));
    CHECK_INT(20, open_lock(NULL, 0, "5555"));
}
