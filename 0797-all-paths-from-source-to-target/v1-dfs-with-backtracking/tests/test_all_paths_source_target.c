#include "all_paths_source_target.h"
#include "vec.h"
#include "test.h"

#define TO(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {TO(1, 2), TO(3), TO(3), {0}};
    CHECK_VEC2("[[0,1,3],[0,2,3]]", all_paths_source_target(one, 4));
    Vec two[] = {TO(4, 3, 1), TO(3, 2, 4), TO(3), TO(4), {0}};
    CHECK_VEC2_ANY("[[0,1,2,3,4],[0,1,3,4],[0,1,4],[0,3,4],[0,4]]", all_paths_source_target(two, 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
