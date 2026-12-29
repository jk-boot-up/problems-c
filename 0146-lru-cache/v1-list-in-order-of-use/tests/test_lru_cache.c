#include "lru_cache.h"
#include "test.h"

TEST(example) {
    LRUCache *c = lru_cache_create(2);
    lru_cache_put(c, 1, 1);
    lru_cache_put(c, 2, 2);
    CHECK_INT(1, lru_cache_get(c, 1));
    lru_cache_put(c, 3, 3);
    CHECK_INT(-1, lru_cache_get(c, 2));
    lru_cache_put(c, 4, 4);
    CHECK_INT(-1, lru_cache_get(c, 1));
    CHECK_INT(3, lru_cache_get(c, 3));
    CHECK_INT(4, lru_cache_get(c, 4));
    lru_cache_free(c);
}

TEST(update_refreshes_recency) {
    LRUCache *c = lru_cache_create(2);
    lru_cache_put(c, 1, 1);
    lru_cache_put(c, 2, 2);
    lru_cache_put(c, 1, 10);
    lru_cache_put(c, 3, 3);
    CHECK_INT(10, lru_cache_get(c, 1));
    CHECK_INT(-1, lru_cache_get(c, 2));
    lru_cache_free(c);
}

int main(void) {
    RUN(example);
    RUN(update_refreshes_recency);
    return test_failures != 0;
}
