#include "shortest_supersequence.h"
#include "test.h"

static bool contains(const char *s, const char *part) {
    for (; *s && *part; s++) part += *s == *part;
    return !*part;
}

static void check(int length, const char *a, const char *b) {
    char *s = shortest_common_supersequence(a, b);
    CHECK_INT(length, (int)strlen(s));
    CHECK(contains(s, a));
    CHECK(contains(s, b));
    free(s);
}

TEST(examples) {
    check(5, "abac", "cab");
    check(8, "aaaaaaaa", "aaaaaaaa");
    check(6, "abc", "xyz");
    check(7, "banana", "ananas");
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
