#include "gray_code.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[0,1,3,2]", gray_code(2));
    CHECK_VEC("[0,1]", gray_code(1));
}

TEST(one_bit_apart) {
    Vec g = gray_code(10);
    bool seen[1024] = {false};
    CHECK_INT(1024, g.len);
    for (int i = 0; i < g.len; i++) {
        int change = g.data[i] ^ g.data[(i + 1) % g.len];
        CHECK(change != 0 && (change & (change - 1)) == 0);
        CHECK(!seen[g.data[i]]);
        seen[g.data[i]] = true;
    }
    vec_free(&g);
}

int main(void) {
    RUN(examples);
    RUN(one_bit_apart);
    return test_failures != 0;
}
