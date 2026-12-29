#include "is_graph_bipartite.h"
#include "vec.h"
#include "test.h"

#define TO(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {TO(1, 2, 3), TO(0, 2), TO(0, 1, 3), TO(0, 2)};
    CHECK(!is_bipartite(one, 4));
    Vec two[] = {TO(1, 3), TO(0, 2), TO(1, 3), TO(0, 2)};
    CHECK(is_bipartite(two, 4));
    Vec three[] = {{0}, TO(2), TO(1)};
    CHECK(is_bipartite(three, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
