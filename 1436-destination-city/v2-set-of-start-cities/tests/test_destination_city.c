#include "destination_city.h"
#include "test.h"

TEST(examples) {
    char *a[][2] = {{"London", "New York"}, {"New York", "Lima"}, {"Lima", "Sao Paulo"}};
    char *b[][2] = {{"B", "C"}, {"D", "B"}, {"C", "A"}}, *c[][2] = {{"A", "Z"}};
    CHECK_STR("Sao Paulo", dest_city(a, 3));
    CHECK_STR("A", dest_city(b, 3));
    CHECK_STR("Z", dest_city(c, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
