#include "add_two_integers.h"

int sum(int num1, int num2) {
    unsigned a = (unsigned)num1, b = (unsigned)num2;
    while (b != 0) {
        unsigned carry = (a & b) << 1;
        a ^= b;
        b = carry;
    }
    return (int)a;
}
