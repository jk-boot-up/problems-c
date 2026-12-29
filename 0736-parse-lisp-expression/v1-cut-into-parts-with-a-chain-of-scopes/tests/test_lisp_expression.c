#include "lisp_expression.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(14, evaluate("(let x 2 (mult x (let x 3 y 4 (add x y))))"));
    CHECK_INT(2, evaluate("(let x 3 x 2 x)"));
    CHECK_INT(5, evaluate("(let x 1 y 2 x (add x y) (add x y))"));
    CHECK_INT(6, evaluate("(let x 2 (add (let x 3 (let x 4 x)) x))"));
    CHECK_INT(4, evaluate("(let a1 3 b2 (add a1 1) b2)"));
    CHECK_INT(-12, evaluate("(mult 3 -4)"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
