#include "count_square_triples.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, count_triples(5));
    CHECK_INT(4, count_triples(10));
    CHECK_INT(0, count_triples(4));
    CHECK_INT(8, count_triples(15));
    CHECK_INT(330, count_triples(250));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
