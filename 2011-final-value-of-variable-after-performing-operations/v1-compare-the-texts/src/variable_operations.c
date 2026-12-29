#include "variable_operations.h"

#include <string.h>

int final_value_after_operations(char *const *operations, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(operations[i], "++X") == 0 || strcmp(operations[i], "X++") == 0) x++;
        else if (strcmp(operations[i], "--X") == 0 || strcmp(operations[i], "X--") == 0) x--;
    }
    return x;
}
