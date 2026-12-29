#include "hidden_sequences.h"

int number_of_arrays(const int *differences, int n, int lower, int upper) {
    int count = 0;
    for (int start = lower; start <= upper; start++) {
        long long value = start;
        int i = 0;
        while (i < n && lower <= value + differences[i] && value + differences[i] <= upper) value += differences[i++];
        count += i == n;
    }
    return count;
}
