#include "sum_of_two_integers.h"

int get_sum(int a, int b) {
    unsigned sum = (unsigned)a, carry = (unsigned)b;
    while (carry != 0) {
        unsigned next = (sum & carry) << 1;
        sum ^= carry;
        carry = next;
    }
    return (int)sum;
}
