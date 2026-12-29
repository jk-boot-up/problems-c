#include "robot_return_to_origin.h"
#include "test.h"

TEST(examples) {
    CHECK(judge_circle("UD"));
    CHECK(!judge_circle("LL"));
    CHECK(judge_circle("URDL"));
    CHECK(!judge_circle("UDL"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
