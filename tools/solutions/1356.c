//// h
/* Sorts the numbers (from 0 to 10,000) by their number of set bits, equal ones by value, in place. */
void sort_by_bits(int *arr, int n);
//// v1
static bool before(int a, int b) {
    int bits_a = __builtin_popcount((unsigned)a), bits_b = __builtin_popcount((unsigned)b);
    return bits_a != bits_b ? bits_a < bits_b : a < b;
}

void sort_by_bits(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int x = arr[i], j = i;
        for (; j > 0 && before(x, arr[j - 1]); j--) arr[j] = arr[j - 1];
        arr[j] = x;
    }
}
//// v2
enum { BASE = 100000 };

void sort_by_bits(int *arr, int n) {
    for (int i = 0; i < n; i++) arr[i] += __builtin_popcount((unsigned)arr[i]) * BASE;
    sort_ints(arr, n);
    for (int i = 0; i < n; i++) arr[i] %= BASE;
}
//// sub
A primitive array needs no comparator. => So the usual comparison of numbers is enough.
**O(n)** — the keys. => **O(1)** — the keys take the places of the values, besides the memory for sorting.
//// test
TEST(examples) {
    int a[] = {0, 1, 2, 3, 4, 5, 6, 7, 8}, b[] = {1024, 512, 256, 128, 64, 32, 16, 8, 4, 2, 1}, c[] = {10000, 10000};
    sort_by_bits(a, 9);
    CHECK_ARR(a, 9, 0, 1, 2, 4, 8, 3, 5, 6, 7);
    sort_by_bits(b, 11);
    CHECK_ARR(b, 11, 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024);
    sort_by_bits(c, 2);
    CHECK_ARR(c, 2, 10000, 10000);
}
