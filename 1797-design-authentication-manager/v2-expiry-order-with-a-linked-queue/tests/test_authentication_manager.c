#include "authentication_manager.h"
#include "test.h"

TEST(examples) {
    AuthenticationManager *m = authentication_manager_create(5);
    authentication_manager_renew(m, "aaa", 1);
    authentication_manager_generate(m, "aaa", 2);
    CHECK_INT(1, authentication_manager_count(m, 6));
    authentication_manager_generate(m, "bbb", 7);
    authentication_manager_renew(m, "aaa", 8);
    authentication_manager_renew(m, "bbb", 10);
    CHECK_INT(0, authentication_manager_count(m, 15));
    authentication_manager_generate(m, "c", 16);
    authentication_manager_renew(m, "c", 18);
    CHECK_INT(1, authentication_manager_count(m, 21));
    CHECK_INT(0, authentication_manager_count(m, 23));
    authentication_manager_generate(m, "left", 30);
    authentication_manager_free(m);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
