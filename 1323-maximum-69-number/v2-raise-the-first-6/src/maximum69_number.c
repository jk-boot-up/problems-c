#include "maximum69_number.h"

int maximum69_number(int num) {
    int place = 0; /* value of the place of the first 6 */
    for (int p = 1, rest = num; rest > 0; p *= 10, rest /= 10) {
        if (rest % 10 == 6) place = p;
    }
    return num + 3 * place;
}
