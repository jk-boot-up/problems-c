#include "exclusive_time.h"
#include "test.h"

TEST(examples) {
    int time[2];
    exclusive_time(2, STRS("0:start:0", "1:start:2", "1:end:5", "0:end:6"), time);
    CHECK_ARR(time, 2, 3, 4);
    exclusive_time(1, STRS("0:start:0", "0:start:2", "0:end:5", "0:start:6", "0:end:6", "0:end:7"), time);
    CHECK_ARR(time, 1, 8);
    exclusive_time(2, STRS("0:start:0", "0:start:2", "0:end:5", "1:start:6", "1:end:6", "0:end:7"), time);
    CHECK_ARR(time, 2, 7, 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
