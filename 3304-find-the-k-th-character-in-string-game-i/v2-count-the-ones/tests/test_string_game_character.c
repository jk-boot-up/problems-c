#include "string_game_character.h"
#include "test.h"

TEST(examples) {
    CHECK_INT('b', kth_character(5));
    CHECK_INT('c', kth_character(10));
    CHECK_INT('a', kth_character(1));
    CHECK_INT('i', kth_character(256));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
