#include "kth_symbol_in_grammar.h"

int kth_grammar(int n, int k) {
    (void)n; /* the beginning is the same in all rows */
    int symbol = 0;
    for (int x = k - 1; x != 0; x &= x - 1) symbol = 1 - symbol; /* removes the lowest 1 */
    return symbol;
}
