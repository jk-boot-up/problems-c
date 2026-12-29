#include "keys_and_rooms.h"
#include "vec.h"
#include "test.h"

#define KEYS(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {KEYS(1), KEYS(2), KEYS(3), {0}};
    CHECK(can_visit_all_rooms(one, 4));
    Vec two[] = {KEYS(1, 3), KEYS(3, 0, 1), KEYS(2), KEYS(0)};
    CHECK(!can_visit_all_rooms(two, 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
