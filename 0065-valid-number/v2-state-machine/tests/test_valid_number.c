#include "valid_number.h"
#include "test.h"

TEST(valid) {
    const char *numbers[] = {"2", "0089", "-0.1", "+3.14", "4.", "-.9", "2e10", "-90E3", "3e+7", "53.5e93"};
    for (int i = 0; i < 10; i++) CHECK(is_number(numbers[i]));
}

TEST(invalid) {
    const char *texts[] = {"abc", "1a", "1e", "e3", "99e2.5", "--6", "-+3", "95a54e53", "."};
    for (int i = 0; i < 9; i++) CHECK(!is_number(texts[i]));
}

int main(void) {
    RUN(valid);
    RUN(invalid);
    return test_failures != 0;
}
