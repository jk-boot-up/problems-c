#include "lfu_cache.h"
#include "test.h"

TEST(example) {
    LFUCache *c = lfu_cache_create(2);
    lfu_cache_put(c, 1, 1);
    lfu_cache_put(c, 2, 2);
    CHECK_INT(1, lfu_cache_get(c, 1));
    lfu_cache_put(c, 3, 3);
    CHECK_INT(-1, lfu_cache_get(c, 2));
    CHECK_INT(3, lfu_cache_get(c, 3));
    lfu_cache_put(c, 4, 4);
    CHECK_INT(-1, lfu_cache_get(c, 1));
    CHECK_INT(3, lfu_cache_get(c, 3));
    CHECK_INT(4, lfu_cache_get(c, 4));
    lfu_cache_free(c);
}

TEST(single_entry) {
    LFUCache *c = lfu_cache_create(1);
    lfu_cache_put(c, 5, 1);
    lfu_cache_put(c, 5, 2);
    CHECK_INT(2, lfu_cache_get(c, 5));
    lfu_cache_put(c, 6, 9);
    CHECK_INT(-1, lfu_cache_get(c, 5));
    lfu_cache_free(c);
}

int main(void) {
    RUN(example);
    RUN(single_entry);
    return test_failures != 0;
}
