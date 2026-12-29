#include "trie.h"
#include "test.h"

TEST(example) {
    Trie *t = trie_create();
    trie_insert(t, "apple");
    CHECK(trie_search(t, "apple"));
    CHECK(!trie_search(t, "app"));
    CHECK(trie_starts_with(t, "app"));
    trie_insert(t, "app");
    CHECK(trie_search(t, "app"));
    CHECK(!trie_starts_with(t, "b"));
    trie_free(t);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}
