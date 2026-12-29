#include "ugly_number.h"
#include "test.h"

TEST(check) {
    int ugly[] = {6, 1, 8, 30}, others[] = {14, 0, -6, 7, INT_MAX};
    for (int i = 0; i < 4; i++) CHECK(is_ugly(ugly[i]));
    for (int i = 0; i < 5; i++) CHECK(!is_ugly(others[i]));
}

int main(void) {
    RUN(check);
    return test_failures != 0;
}
