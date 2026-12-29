#include "all_one.h"
#include "util.h"
#include "test.h"

TEST(examples) {
    AllOne *a = all_one_create();
    CHECK_STR("", all_one_get_max_key(a));
    all_one_inc(a, "hello");
    all_one_inc(a, "hello");
    CHECK_STR("hello", all_one_get_max_key(a));
    CHECK_STR("hello", all_one_get_min_key(a));
    all_one_inc(a, "leet");
    CHECK_STR("hello", all_one_get_max_key(a));
    CHECK_STR("leet", all_one_get_min_key(a));
    all_one_dec(a, "leet");
    CHECK_STR("hello", all_one_get_min_key(a));
    all_one_inc(a, "x");
    all_one_inc(a, "x");
    all_one_inc(a, "x");
    all_one_dec(a, "hello");
    CHECK_STR("x", all_one_get_max_key(a));
    CHECK_STR("hello", all_one_get_min_key(a));
    all_one_dec(a, "hello");
    all_one_dec(a, "x");
    CHECK_STR("x", all_one_get_min_key(a));
    all_one_free(a);
}

TEST(matches_counters) {
    enum { KEYS = 6 };
    char *keys[KEYS] = {"a", "b", "c", "d", "e", "f"};
    int count[KEYS] = {0};
    unsigned seed = 13;
    AllOne *a = all_one_create();
    for (int call = 0; call < 500; call++) {
        seed = seed * 1103515245u + 12345u;
        int k = (int)(seed / 65536 % KEYS), least = INT_MAX, most = 0;
        seed = seed * 1103515245u + 12345u;
        bool up = count[k] == 0 || seed / 65536 % 2 == 0;
        count[k] += up ? 1 : -1;
        if (up) all_one_inc(a, keys[k]); else all_one_dec(a, keys[k]);
        for (int i = 0; i < KEYS; i++) {
            most = imax(most, count[i]);
            if (count[i] > 0) least = imin(least, count[i]);
        }
        if (most == 0) continue;
        CHECK_INT(most, count[all_one_get_max_key(a)[0] - 'a']);
        CHECK_INT(least, count[all_one_get_min_key(a)[0] - 'a']);
    }
    all_one_free(a);
}

int main(void) {
    RUN(examples);
    RUN(matches_counters);
    return test_failures != 0;
}
