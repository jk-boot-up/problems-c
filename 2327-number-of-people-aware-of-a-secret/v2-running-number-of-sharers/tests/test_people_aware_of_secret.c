#include "people_aware_of_secret.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, people_aware_of_secret(6, 2, 4));
    CHECK_INT(6, people_aware_of_secret(4, 1, 3));
    CHECK_INT(653668527, people_aware_of_secret(684, 18, 496));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
