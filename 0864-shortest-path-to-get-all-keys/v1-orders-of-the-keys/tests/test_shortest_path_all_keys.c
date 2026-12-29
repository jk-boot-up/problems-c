#include "shortest_path_all_keys.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, shortest_path_all_keys(STRS("@.a..", "###.#", "b.A.B")));
    CHECK_INT(6, shortest_path_all_keys(STRS("@..aA", "..B#.", "....b")));
    CHECK_INT(-1, shortest_path_all_keys(STRS("@Aa")));
    CHECK_INT(1, shortest_path_all_keys(STRS("@a")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
