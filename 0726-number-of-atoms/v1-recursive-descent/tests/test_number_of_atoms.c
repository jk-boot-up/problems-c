#include "number_of_atoms.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("H2O", count_of_atoms("H2O"));
    CHECK_STR_FREE("H2MgO2", count_of_atoms("Mg(OH)2"));
    CHECK_STR_FREE("K4N2O14S4", count_of_atoms("K4(ON(SO3)2)2"));
    CHECK_STR_FREE("Be32", count_of_atoms("Be32"));
    CHECK_STR_FREE("HO", count_of_atoms("(OH)"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
