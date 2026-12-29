//// h
/* Returns how many different even numbers from 100 to 999 can be formed with the n digits, each used at most once. */
int total_numbers(const int *digits, int n);
//// v1
int total_numbers(const int *digits, int n) {
    HashMap found = {0};
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            for (int c = 0; c < n; c++) {
                if (a == b || b == c || a == c || digits[a] == 0 || digits[c] % 2 == 1) continue;
                map_add(&found, 100 * digits[a] + 10 * digits[b] + digits[c]);
            }
        }
    }
    int count = found.size;
    map_free(&found);
    return count;
}
//// v2
int total_numbers(const int *digits, int n) {
    int stock[10] = {0}, count = 0;
    for (int i = 0; i < n; i++) stock[digits[i]]++;
    for (int x = 100; x < 1000; x += 2) {
        int a = x / 100, b = x / 10 % 10, c = x % 10;
        stock[a]--;
        stock[b]--;
        stock[c]--;
        count += stock[a] >= 0 && stock[b] >= 0 && stock[c] >= 0;
        stock[a]++;
        stock[b]++;
        stock[c]++;
    }
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(12, total_numbers(INTS(1, 2, 3, 4)));
    CHECK_INT(2, total_numbers(INTS(0, 2, 2)));
    CHECK_INT(1, total_numbers(INTS(6, 6, 6)));
    CHECK_INT(0, total_numbers(INTS(1, 3, 5)));
}
