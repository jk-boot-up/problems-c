#include "count_and_say.h"
#include "test.h"

TEST(terms) {
    const char *terms[] = {"1", "11", "21", "1211", "111221", "312211"};
    for (int n = 1; n <= 6; n++) CHECK_STR_FREE(terms[n - 1], count_and_say(n));
}

int main(void) {
    RUN(terms);
    return test_failures != 0;
}
