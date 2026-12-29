#include "employee_importance.h"
#include "test.h"

TEST(examples) {
    Employee a[] = {{1, 5, INTS(2, 3)}, {2, 3, NULL, 0}, {3, 3, NULL, 0}}, b[] = {{1, 2, INTS(5)}, {5, -3, NULL, 0}};
    Employee c[] = {{4, 4, NULL, 0}, {1, 1, INTS(2)}, {3, 3, INTS(4)}, {2, 2, INTS(3)}};
    CHECK_INT(11, get_importance(a, 3, 1));
    CHECK_INT(-3, get_importance(b, 2, 5));
    CHECK_INT(10, get_importance(c, 4, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
