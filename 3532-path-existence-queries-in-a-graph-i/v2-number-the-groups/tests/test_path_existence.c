#include "path_existence.h"
#include "test.h"

TEST(examples) {
    bool out[4];
    path_existence_queries(2, (int[]){1, 3}, 1, ROWS(2, {0, 0}, {0, 1}), out);
    CHECK(out[0] && !out[1]);
    path_existence_queries(4, (int[]){2, 5, 6, 8}, 2, ROWS(2, {0, 1}, {0, 2}, {1, 3}, {2, 3}), out);
    CHECK(!out[0] && !out[1] && out[2] && out[3]);
    path_existence_queries(3, (int[]){4, 4, 4}, 0, ROWS(2, {2, 0}), out);
    CHECK(out[0]);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
