#include "replace_with_greatest_on_right.h"

#include "util.h"

void replace_elements(int *arr, int n) {
    int largest = -1; /* of all numbers behind i */
    for (int i = n - 1; i >= 0; i--) {
        int x = arr[i];
        arr[i] = largest;
        largest = imax(largest, x);
    }
}
