#include "variable_operations.h"

int final_value_after_operations(char *const *operations, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) x += 44 - operations[i][1];
    return x;
}
