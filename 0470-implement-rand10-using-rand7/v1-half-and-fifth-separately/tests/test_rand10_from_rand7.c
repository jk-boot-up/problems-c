#include "rand10_from_rand7.h"
#include "test.h"

static int rand7(void) {
    static unsigned seed = 42;
    seed = seed * 1103515245u + 12345u;
    return (int)(seed / 65536 % 7) + 1;
}

TEST(all_equally_likely) {
    int count[11] = {0};
    for (int i = 0; i < 100000; i++) {
        int x = rand10(rand7);
        CHECK(1 <= x && x <= 10);
        count[x]++;
    }
    for (int x = 1; x <= 10; x++) CHECK(abs(count[x] - 10000) < 800);
}

int main(void) {
    RUN(all_equally_likely);
    return test_failures != 0;
}
