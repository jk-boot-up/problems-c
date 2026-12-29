#include "random_pick_with_weight.h"
#include "test.h"

TEST(single_index) {
    WeightedPicker *picker = weighted_picker_create(INTS(1));
    CHECK_INT(0, weighted_picker_pick(picker));
    weighted_picker_free(picker);
}

TEST(frequencies_follow_the_weights) {
    srand(7);
    WeightedPicker *picker = weighted_picker_create(INTS(1, 3, 6));
    int seen[3] = {0};
    for (int i = 0; i < 100000; i++) seen[weighted_picker_pick(picker)]++;
    CHECK(abs(seen[0] - 10000) < 700);
    CHECK(abs(seen[1] - 30000) < 1000);
    CHECK(abs(seen[2] - 60000) < 1000);
    weighted_picker_free(picker);
}

int main(void) {
    RUN(single_index);
    RUN(frequencies_follow_the_weights);
    return test_failures != 0;
}
