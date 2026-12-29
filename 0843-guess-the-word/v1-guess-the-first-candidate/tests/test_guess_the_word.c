#include "guess_the_word.h"
#include "test.h"

static const char *secret;
static int calls;
static bool found;

static int guess(const char *word) {
    int count = 0;
    for (int i = 0; i < 6; i++) count += word[i] == secret[i];
    calls++;
    if (count == 6) found = true;
    return count;
}

static void check(const char *word, char *const *words, int n) {
    secret = word;
    calls = 0;
    found = false;
    find_secret_word(words, n, guess);
    CHECK(found);
    CHECK(calls <= 10);
}

TEST(examples) {
    check("acckzz", STRS("acckzz", "ccbazz", "eiowzz", "abcczz"));
    check("hamada", STRS("hamada", "khaled"));
    check("eiowzz", STRS("acckzz", "ccbazz", "eiowzz", "abcczz"));
    check("zzzzzz", STRS("zzzzzz"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
