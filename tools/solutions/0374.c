//// h
/* The game: returns -1 if num is too high, 1 if it is too low and 0 if it is the number. */
typedef int (*Guess)(int num);

/* Finds the secret number from 1 to n. */
int guess_number(int n, Guess guess);
//// v1
int guess_number(int n, Guess guess) {
    int low = 1, high = n;
    while (true) {
        int third = (high - low) / 3, a = low + third, b = high - third;
        int first = guess(a), second = guess(b);
        if (first == 0) return a;
        if (second == 0) return b;
        if (first < 0) {
            high = a - 1;
        } else if (second > 0) {
            low = b + 1;
        } else {
            low = a + 1;
            high = b - 1;
        }
    }
}
//// v2
int guess_number(int n, Guess guess) {
    int lo = 1, hi = n;
    while (true) {
        int mid = lo + (hi - lo) / 2, answer = guess(mid);
        if (answer == 0) return mid;
        if (answer < 0) hi = mid - 1; else lo = mid + 1;
    }
}
//// sub
(Here the API is a method of the same class, initialised with the hidden pick.) => (Here the API is passed as a function pointer.)
//// test
static int pick;

static int guess(int num) { return (pick > num) - (pick < num); }

TEST(finds) {
    int games[][2] = {{10, 6}, {1, 1}, {2, 2}, {2147483647, 2147483647}, {2126753390, 1702766719}}; /* n and the number */
    for (int i = 0; i < 5; i++) {
        pick = games[i][1];
        CHECK_INT(pick, guess_number(games[i][0], guess));
    }
}
