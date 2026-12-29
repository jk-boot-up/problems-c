#ifndef KTH_SYMBOL_IN_GRAMMAR_H
#define KTH_SYMBOL_IN_GRAMMAR_H

/* Row 1 is 0; each next row replaces 0 by 01 and 1 by 10. Returns the k-th symbol of row n (both from 1 on). */
int kth_grammar(int n, int k);

#endif
