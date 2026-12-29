#include "hamster_food_buckets.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, minimum_buckets("H..H"));
    CHECK_INT(1, minimum_buckets(".H.H."));
    CHECK_INT(-1, minimum_buckets(".HHH."));
    CHECK_INT(-1, minimum_buckets("H"));
    CHECK_INT(0, minimum_buckets("..."));
    CHECK_INT(3, minimum_buckets(".HH.H.H.H.."));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
