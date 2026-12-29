#include "hidden_sequences.h"

#include "util.h"

int number_of_arrays(const int *differences, int n, int lower, int upper) {
    long long value = 0, min = 0, max = 0; /* of the sequence that starts with 0 */
    for (int i = 0; i < n; i++) {
        value += differences[i];
        min = lmin(min, value);
        max = lmax(max, value);
    }
    return (int)lmax(0, (upper - lower) - (max - min) + 1);
}
