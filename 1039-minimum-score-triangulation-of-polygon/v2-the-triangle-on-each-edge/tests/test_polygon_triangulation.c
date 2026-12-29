#include "polygon_triangulation.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, min_score_triangulation(INTS(1, 2, 3)));
    CHECK_INT(144, min_score_triangulation(INTS(3, 7, 4, 5)));
    CHECK_INT(13, min_score_triangulation(INTS(1, 3, 1, 4, 1, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
