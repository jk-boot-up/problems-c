#include "maximum_population_year.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1993, maximum_population(ROWS(2, {1993, 1999}, {2000, 2010})));
    CHECK_INT(1960, maximum_population(ROWS(2, {1950, 1961}, {1960, 1971}, {1970, 1981})));
    CHECK_INT(1950, maximum_population(ROWS(2, {1950, 2050})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
