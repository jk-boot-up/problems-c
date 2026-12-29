#include "equations_possible.h"
#include "test.h"

TEST(examples) {
    CHECK(!equations_possible(STRS("a==b", "b!=a")));
    CHECK(equations_possible(STRS("b==a", "a==b")));
    CHECK(!equations_possible(STRS("a!=a")));
    CHECK(!equations_possible(STRS("a==b", "b!=c", "c==a")));
    CHECK(equations_possible(STRS("a==b", "c!=d", "b==e")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
