#include "accounts_merge.h"
#include "vec.h"
#include "test.h"

#define ACCOUNT(...) {.data = (char *[]){__VA_ARGS__}, .len = COUNT(char *, __VA_ARGS__)}

/* Checks and releases the merged account with this first email. */
static void check_person(StrVec *merged, int count, const char *email, const char *expected) {
    for (int i = 0; i < count; i++) {
        if (merged[i].len == 0 || strcmp(merged[i].data[1], email) != 0) continue;
        CHECK_STRVEC(expected, merged[i]);
        merged[i] = (StrVec){0};
        return;
    }
    CHECK(!"person found");
}

TEST(examples) {
    StrVec merged[4];
    StrVec one[] = {ACCOUNT("John", "johnsmith@m", "john_ny@m"), ACCOUNT("John", "johnsmith@m", "john00@m"),
                    ACCOUNT("Mary", "mary@m"), ACCOUNT("John", "bravo@m")};
    CHECK_INT(3, accounts_merge(one, 4, merged));
    check_person(merged, 3, "john00@m", "[John,john00@m,john_ny@m,johnsmith@m]");
    check_person(merged, 3, "mary@m", "[Mary,mary@m]");
    check_person(merged, 3, "bravo@m", "[John,bravo@m]");
    StrVec two[] = {ACCOUNT("A", "a", "b"), ACCOUNT("A", "c", "d"), ACCOUNT("A", "b", "c")};
    CHECK_INT(1, accounts_merge(two, 3, merged));
    check_person(merged, 1, "a", "[A,a,b,c,d]");
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
