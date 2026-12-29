#include "ways_to_compute.h"
#include "util.h"
#include "vec.h"
#include "test.h"

static Vec sorted(const char *expression) {
    Vec results = diff_ways_to_compute(expression);
    sort_ints(results.data, results.len);
    return results;
}

TEST(examples) {
    CHECK_VEC("[0,2]", sorted("2-1-1"));
    CHECK_VEC("[-34,-14,-10,-10,10]", sorted("2*3-4*5"));
    CHECK_VEC("[11]", sorted("11"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
