#include "design_hash_map.h"
#include "test.h"

TEST(example) {
    DesignHashMap *m = design_hash_map_create();
    design_hash_map_put(m, 1, 1);
    design_hash_map_put(m, 2, 2);
    CHECK_INT(1, design_hash_map_get(m, 1));
    CHECK_INT(-1, design_hash_map_get(m, 3));
    design_hash_map_put(m, 2, 1);
    CHECK_INT(1, design_hash_map_get(m, 2));
    design_hash_map_remove(m, 2);
    CHECK_INT(-1, design_hash_map_get(m, 2));
    design_hash_map_free(m);
}

TEST(many_keys_and_collisions) {
    DesignHashMap *m = design_hash_map_create();
    for (int k = 0; k < 5000; k++) design_hash_map_put(m, k * 16, k);
    for (int k = 0; k < 5000; k++) CHECK_INT(k, design_hash_map_get(m, k * 16));
    for (int k = 0; k < 5000; k += 2) design_hash_map_remove(m, k * 16);
    CHECK_INT(-1, design_hash_map_get(m, 0));
    CHECK_INT(1, design_hash_map_get(m, 16));
    design_hash_map_free(m);
}

int main(void) {
    RUN(example);
    RUN(many_keys_and_collisions);
    return test_failures != 0;
}
