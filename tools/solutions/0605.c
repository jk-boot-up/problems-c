//// h
/* 1 is a flower, 0 an empty place. Returns whether n more flowers fit without two flowers side by side. */
bool can_place_flowers(const int *flowerbed, int size, int n);
//// v1
bool can_place_flowers(const int *flowerbed, int size, int n) {
    int empty = 1, room = 0; /* as if there were an empty place before the bed */
    for (int i = 0; i < size; i++) {
        if (flowerbed[i] == 0) {
            empty++;
        } else {
            room += (empty - 1) / 2;
            empty = 0;
        }
    }
    room += empty / 2;
    return room >= n;
}
//// v2
bool can_place_flowers(const int *flowerbed, int size, int n) {
    int *bed = copy_ints(flowerbed, size);
    for (int i = 0; i < size && n > 0; i++) {
        bool left_empty = i == 0 || bed[i - 1] == 0;
        bool right_empty = i == size - 1 || bed[i + 1] == 0;
        if (bed[i] == 0 && left_empty && right_empty) {
            bed[i] = 1;
            n--;
        }
    }
    free(bed);
    return n <= 0;
}
//// test
TEST(examples) {
    CHECK(can_place_flowers(INTS(1, 0, 0, 0, 1), 1));
    CHECK(!can_place_flowers(INTS(1, 0, 0, 0, 1), 2));
    CHECK(can_place_flowers(INTS(0, 0, 1, 0, 0), 2));
    CHECK(can_place_flowers(INTS(0), 1));
}
