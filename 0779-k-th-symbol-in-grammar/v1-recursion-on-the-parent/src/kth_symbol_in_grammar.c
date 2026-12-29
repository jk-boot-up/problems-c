#include "kth_symbol_in_grammar.h"

int kth_grammar(int n, int k) {
    if (n == 1) return 0;
    int parent = kth_grammar(n - 1, (k + 1) / 2);
    return k % 2 == 1 ? parent : 1 - parent;
}
