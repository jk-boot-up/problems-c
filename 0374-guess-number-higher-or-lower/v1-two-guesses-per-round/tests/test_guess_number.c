#include "guess_number.h"
#include "test.h"

static int pick;

static int guess(int num) { return (pick > num) - (pick < num); }

TEST(finds) {
    int games[][2] = {{10, 6}, {1, 1}, {2, 2}, {2147483647, 2147483647}, {2126753390, 1702766719}}; /* n and the number */
    for (int i = 0; i < 5; i++) {
        pick = games[i][1];
        CHECK_INT(pick, guess_number(games[i][0], guess));
    }
}

int main(void) {
    RUN(finds);
    return test_failures != 0;
}
