//// h
/* Returns the length of the longest contiguous part with at most two different fruits (numbers >= 0). */
int total_fruit(const int *fruits, int n);
//// v1
int total_fruit(const int *fruits, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        int a = fruits[i], b = -1, j = i;
        for (; j < n; j++) {
            if (fruits[j] == a || fruits[j] == b) continue;
            if (b != -1) break;
            b = fruits[j];
        }
        best = imax(best, j - i);
    }
    return best;
}
//// v2
int total_fruit(const int *fruits, int n) {
    HashMap count = {0};
    int left = 0, best = 0;
    for (int right = 0; right < n; right++) {
        ++*map_at(&count, fruits[right]);
        while (count.size > 2) {
            int fruit = fruits[left++];
            if (--*map_at(&count, fruit) == 0) map_remove(&count, fruit);
        }
        best = imax(best, right - left + 1);
    }
    map_free(&count);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, total_fruit(INTS(1, 2, 1)));
    CHECK_INT(3, total_fruit(INTS(0, 1, 2, 2)));
    CHECK_INT(4, total_fruit(INTS(1, 2, 3, 2, 2)));
    CHECK_INT(5, total_fruit(INTS(3, 3, 3, 1, 2, 1, 1, 2, 3, 3, 4)));
}
