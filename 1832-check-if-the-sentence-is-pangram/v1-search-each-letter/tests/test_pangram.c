#include "pangram.h"
#include "test.h"

TEST(examples) {
    CHECK(check_if_pangram("thequickbrownfoxjumpsoverthelazydog"));
    CHECK(!check_if_pangram("leetcode"));
    CHECK(check_if_pangram("abcdefghijklmnopqrstuvwxyz"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
