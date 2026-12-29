#include "longest_happy_string.h"
#include "test.h"

static void check(int a, int b, int c, int length) {
    char *s = longest_diverse_string(a, b, c);
    int count[128] = {0};
    CHECK_INT(length, strlen(s));
    CHECK(!strstr(s, "aaa") && !strstr(s, "bbb") && !strstr(s, "ccc"));
    for (int i = 0; s[i]; i++) count[(int)s[i]]++;
    CHECK(count['a'] <= a && count['b'] <= b && count['c'] <= c);
    free(s);
}

TEST(examples) {
    check(1, 1, 7, 8);
    check(7, 1, 0, 5);
    check(2, 2, 1, 5);
    check(0, 0, 5, 2);
    check(4, 4, 4, 12);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
