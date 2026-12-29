//// h
/*
 * Returns all different even numbers from 100 to 999 that can be formed with the n digits, each used at most once, sorted.
 * The caller frees them.
 */
Vec find_even_numbers(const int *digits, int n);
//// v1
Vec find_even_numbers(const int *digits, int n) {
    bool found[1000] = {false};
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            for (int c = 0; c < n; c++) {
                if (a == b || b == c || a == c || digits[a] == 0 || digits[c] % 2 == 1) continue;
                found[100 * digits[a] + 10 * digits[b] + digits[c]] = true;
            }
        }
    }
    Vec out = {0};
    for (int x = 100; x < 1000; x += 2) {
        if (found[x]) vec_push(&out, x);
    }
    return out;
}
//// v2
Vec find_even_numbers(const int *digits, int n) {
    int count[10] = {0};
    for (int i = 0; i < n; i++) count[digits[i]]++;
    Vec out = {0};
    for (int x = 100; x < 1000; x += 2) {
        int a = x / 100, b = x / 10 % 10, c = x % 10;
        count[a]--;
        count[b]--;
        count[c]--;
        if (count[a] >= 0 && count[b] >= 0 && count[c] >= 0) vec_push(&out, x);
        count[a]++;
        count[b]++;
        count[c]++;
    }
    return out;
}
//// sub
Choose three different indices and collect the numbers in a sorted set. => Choose three different indices and mark the number that they form.
The set removes duplicates and sorts at the same time; it never holds more than 450 numbers. => One mark for each number up to 999 removes the duplicates; reading the marks in order gives the numbers sorted.
**O(1)** — at most 450 numbers. => **O(1)** — 1,000 marks, besides the result.
//// test
TEST(examples) {
    CHECK_VEC("[102,120,130,132,210,230,302,310,312,320]", find_even_numbers(INTS(2, 1, 3, 0)));
    CHECK_VEC("[222,228,282,288,822,828,882]", find_even_numbers(INTS(2, 2, 8, 8, 2)));
    CHECK_VEC("[]", find_even_numbers(INTS(3, 7, 5)));
}
