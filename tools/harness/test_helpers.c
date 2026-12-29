/* Tests for the shared helpers in tools/helpers/: "make test-helpers" compares them with simple arrays. */
#include "hash_map.h"
#include "heap.h"
#include "list_node.h"
#include "tree_node.h"
#include "util.h"
#include "vec.h"

#include "test.h"

static unsigned seed = 1;

static int next_random(int limit) {
    seed = seed * 1103515245u + 12345u;
    return (int)(seed / 65536 % (unsigned)limit);
}

TEST(hash_map_matches_array) {
    enum { KEYS = 500 };
    static long long value[KEYS];
    static bool present[KEYS];
    HashMap m = {0};
    int size = 0;
    CHECK(!map_has(&m, 3) && !map_remove(&m, 3) && !map_next(&m, NULL));
    for (int step = 0; step < 20000; step++) {
        int k = next_random(KEYS), v = next_random(1000);
        long long key = (k - KEYS / 2) * (k % 3 == 0 ? 10000000019LL : 1LL); /* also negative and large keys */
        switch (next_random(4)) {
        case 0:
            map_put(&m, key, v);
            size += !present[k];
            present[k] = true;
            value[k] = v;
            break;
        case 1:
            CHECK(map_remove(&m, key) == present[k]);
            size -= present[k];
            present[k] = false;
            break;
        case 2:
            CHECK(map_add(&m, key) == !present[k]);
            if (!present[k]) value[k] = 0;
            size += !present[k];
            present[k] = true;
            break;
        default:
            CHECK_INT(present[k] ? value[k] : -1, map_get(&m, key, -1));
        }
        CHECK_INT(size, m.size);
    }
    int visited = 0;
    long long sum = 0, expected = 0;
    for (MapEntry *e = NULL; (e = map_next(&m, e)); visited++) sum += e->value;
    for (int k = 0; k < KEYS; k++) expected += present[k] ? value[k] : 0;
    CHECK_INT(size, visited);
    CHECK_INT(expected, sum);
    map_free(&m);
    CHECK_INT(0, m.size);
}

TEST(string_map) {
    StrMap m = {0};
    char key[16];
    for (int i = 0; i < 1000; i++) {
        snprintf(key, sizeof key, "k%d", i % 250);
        ++*smap_at(&m, key); /* the map keeps its own copy of the key */
    }
    CHECK_INT(250, m.map.size);
    CHECK_INT(4, smap_get(&m, "k249", 0));
    CHECK_INT(-1, smap_get(&m, "k250", -1));
    CHECK(smap_add(&m, "") && !smap_add(&m, "") && smap_has(&m, ""));
    /* "Aa" and "BB" have the same hash */
    smap_put(&m, "Aa", 1);
    smap_put(&m, "BB", 2);
    CHECK(smap_remove(&m, "Aa") && !smap_has(&m, "Aa"));
    CHECK_INT(2, smap_get(&m, "BB", 0));
    smap_free(&m);
}

TEST(heap_sorts) {
    Heap h = {0};
    for (int round = 0; round < 50; round++) {
        for (int i = 0; i < 100; i++) {
            int key = next_random(20) - 10, key2 = next_random(20);
            heap_push(&h, key, key2, 100 * key + key2);
        }
        HeapItem last = {LLONG_MIN, 0, 0};
        for (int left = round == 49 ? 0 : 40; h.len > left;) { /* pushes and pops take turns */
            CHECK_INT(heap_top(&h).key, h.data[0].key);
            HeapItem item = heap_pop(&h);
            CHECK(!heap_less(item, last));
            CHECK_INT(100 * item.key + item.key2, item.value);
            last = item;
        }
    }
    heap_free(&h);
}

TEST(vectors) {
    Vec v = {0};
    for (int i = 0; i < 100; i++) vec_push(&v, i);
    CHECK_INT(99, vec_top(&v));
    CHECK_INT(99, vec_pop(&v));
    CHECK_INT(99, v.len);
    vec_free(&v);
    Vec2 rows = {0};
    StrVec words = {0};
    for (int i = 0; i < 20; i++) {
        vec2_push(&rows, vec_copy((int[]){i, i + 1}, 2));
        strvec_push(&words, copy_str("x"));
    }
    CHECK_INT(20, rows.data[19].data[1]);
    CHECK_INT(20, words.len);
    vec2_free(&rows);
    strvec_free(&words);
}

TEST(string_buffer) {
    StrBuf b = {0};
    CHECK_STR_FREE("", sb_take(&b));
    sb_str(&b, "n = ");
    sb_int(&b, LLONG_MIN);
    sb_char(&b, ' ');
    sb_int(&b, 0);
    sb_mem(&b, "abc", 2);
    CHECK_STR_FREE("n = -9223372036854775808 0ab", sb_take(&b));
    CHECK_INT(0, b.len);
}

TEST(lists_and_trees) {
    ListNode *list = LIST(1, 2, 3);
    CHECK_INT(3, list_length(list));
    CHECK_LIST("[1,2,3]", list);
    TreeNode *tree = TREE(1, NIL, 2, 3);
    CHECK_INT(3, tree_size(tree));
    CHECK_INT(2, tree->right->val);
    CHECK_INT(3, tree->right->left->val);
    CHECK(tree_find(tree, 3) == tree->right->left && !tree_find(tree, 9));
    CHECK_TREE("[1,null,2,3]", tree);
    CHECK_TREE("[]", TREE(NIL));
}

TEST(utilities) {
    int a[] = {3, INT_MIN, INT_MAX, 0};
    sort_ints(a, 4);
    CHECK_ARR(a, 4, INT_MIN, 0, 3, INT_MAX);
    CHECK_INT(-2, imin(-2, 5));
    CHECK_INT(5000000000LL, lmax(5000000000LL, 1));
    CHECK_STR_FREE("ab", copy_mem("abc", 2));
}

int main(void) {
    RUN(hash_map_matches_array);
    RUN(string_map);
    RUN(heap_sorts);
    RUN(vectors);
    RUN(string_buffer);
    RUN(lists_and_trees);
    RUN(utilities);
    return test_failures != 0;
}
