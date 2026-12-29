//// h
/*
 * On day i it rains on lake rains[i], or it is dry (0) and one lake can be dried. No lake may get rain while it is full.
 * Writes -1 for each rainy day and the lake to dry for each dry day to out; returns false if a flood is certain.
 */
bool avoid_flood(const int *rains, int n, int *out);
//// v1
bool avoid_flood(const int *rains, int n, int *out) {
    HashMap last_rain = {0};
    bool possible = true;
    memset(out, 0, (size_t)n * sizeof *out);
    for (int day = 0; day < n && possible; day++) {
        int lake = rains[day];
        if (lake == 0) continue;
        out[day] = -1;
        int dry = (int)map_get(&last_rain, lake, -1);
        map_put(&last_rain, lake, day);
        if (dry < 0) continue;
        while (dry < day && out[dry] != 0) dry++;
        possible = dry < day;
        if (possible) out[dry] = lake;
    }
    for (int i = 0; i < n; i++) {
        if (out[i] == 0) out[i] = 1;
    }
    map_free(&last_rain);
    return possible;
}
//// v2
bool avoid_flood(const int *rains, int n, int *out) {
    HashMap last_rain = {0};
    Vec dry_days = {0}; /* the unused ones in ascending order */
    bool possible = true;
    for (int day = 0; day < n && possible; day++) {
        int lake = rains[day];
        out[day] = lake == 0 ? 1 : -1;
        if (lake == 0) {
            vec_push(&dry_days, day);
            continue;
        }
        int last = (int)map_get(&last_rain, lake, -1);
        map_put(&last_rain, lake, day);
        if (last < 0) continue;
        int lo = 0, hi = dry_days.len; /* search the first dry day after the last rain */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (dry_days.data[mid] < last) lo = mid + 1; else hi = mid;
        }
        possible = lo < dry_days.len;
        if (!possible) continue;
        out[dry_days.data[lo]] = lake;
        memmove(dry_days.data + lo, dry_days.data + lo + 1, (size_t)(--dry_days.len - lo) * sizeof(int));
    }
    map_free(&last_rain);
    vec_free(&dry_days);
    return possible;
}
//// sub
Sorted set of dry days => Sorted array of dry days
**Without a sorted set.** => **Without a list of dry days.**
Keep the unused dry days in a sorted set. => Keep the unused dry days in an array; new ones come at the end, so it is always sorted.
**O(n log n)** — operations on the sorted set. => **O(n²)** — in the worst case: a search takes O(log n), but removing a day shifts the later ones, which `memmove` does very fast.
//// test
static void valid(const int *rains, int n) {
    int out[8];
    bool full[100] = {false};
    CHECK(avoid_flood(rains, n, out));
    for (int i = 0; i < n; i++) {
        if (rains[i] > 0) {
            CHECK_INT(-1, out[i]);
            CHECK(!full[rains[i]]);
            full[rains[i]] = true;
        } else {
            CHECK(out[i] > 0 && out[i] < 100);
            full[out[i] % 100] = false;
        }
    }
}

TEST(examples) {
    int out[8];
    valid(INTS(1, 2, 3, 4));
    valid(INTS(1, 2, 0, 0, 2, 1));
    valid(INTS(69, 0, 0, 0, 69));
    valid(INTS(1, 0, 2, 0, 2, 1));
    CHECK(!avoid_flood(INTS(1, 2, 0, 1, 2), out));
    CHECK(!avoid_flood(INTS(0, 1, 1), out));
}
