#include "evaluate_division.h"
#include "test.h"

TEST(example) {
    char *equations[][2] = {{"a", "b"}, {"b", "c"}}, *queries[][2] = {{"a", "c"}, {"b", "a"}, {"a", "e"}, {"a", "a"}, {"x", "x"}};
    double *out = calc_equation(equations, (double[]){2.0, 3.0}, 2, queries, 5);
    CHECK_NEAR(6.0, out[0]);
    CHECK_NEAR(0.5, out[1]);
    CHECK_NEAR(-1.0, out[2]);
    CHECK_NEAR(1.0, out[3]);
    CHECK_NEAR(-1.0, out[4]);
    free(out);
}

TEST(disconnected_components) {
    char *equations[][2] = {{"a", "b"}, {"c", "d"}}, *queries[][2] = {{"a", "d"}, {"d", "c"}};
    double *out = calc_equation(equations, (double[]){1.5, 2.5}, 2, queries, 2);
    CHECK_NEAR(-1.0, out[0]);
    CHECK_NEAR(0.4, out[1]);
    free(out);
}

int main(void) {
    RUN(example);
    RUN(disconnected_components);
    return test_failures != 0;
}
