#include "steps_to_one.h"

#include <string.h>

int num_steps(const char *s) {
    int steps = 0, carry = 0;
    for (int i = (int)strlen(s) - 1; i > 0; i--) {
        if (s[i] - '0' + carry == 1) { /* odd: add 1, then halve */
            steps += 2;
            carry = 1;
        } else {
            steps++;
        }
    }
    return steps + carry;
}
