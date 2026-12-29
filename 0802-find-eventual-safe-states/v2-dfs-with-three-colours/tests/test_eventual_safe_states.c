#include "eventual_safe_states.h"
#include "vec.h"
#include "test.h"

#define TO(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {TO(1, 2), TO(2, 3), TO(5), TO(0), TO(5), {0}, {0}};
    CHECK_VEC("[2,4,5,6]", eventual_safe_nodes(one, 7));
    Vec two[] = {TO(1, 2, 3, 4), TO(1, 2), TO(3, 4), TO(0, 4), {0}};
    CHECK_VEC("[4]", eventual_safe_nodes(two, 5));
    Vec three[] = {TO(0)};
    CHECK_VEC("[]", eventual_safe_nodes(three, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
