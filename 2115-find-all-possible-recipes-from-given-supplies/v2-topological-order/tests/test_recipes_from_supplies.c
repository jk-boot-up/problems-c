#include "recipes_from_supplies.h"
#include "vec.h"
#include "test.h"

#define NAMES(...) {.data = (char *[]){__VA_ARGS__}, .len = COUNT(char *, __VA_ARGS__)}

TEST(examples) {
    StrVec bread[] = {NAMES("yeast", "flour")};
    CHECK_STRVEC_ANY("[bread]", find_all_recipes((char *[]){"bread"}, bread, 1, STRS("yeast", "flour", "corn")));
    StrVec three[] = {NAMES("yeast", "flour"), NAMES("bread", "meat"), NAMES("sandwich", "meat", "bread")};
    CHECK_STRVEC_ANY("[bread,burger,sandwich]", find_all_recipes((char *[]){"bread", "sandwich", "burger"}, three, 3,
                                                                 STRS("yeast", "flour", "meat")));
    StrVec circle[] = {NAMES("b"), NAMES("a")}, half[] = {NAMES("c"), NAMES("a", "d")};
    CHECK_STRVEC_ANY("[]", find_all_recipes((char *[]){"a", "b"}, circle, 2, STRS("c")));
    CHECK_STRVEC_ANY("[a]", find_all_recipes((char *[]){"a", "b"}, half, 2, STRS("c")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
