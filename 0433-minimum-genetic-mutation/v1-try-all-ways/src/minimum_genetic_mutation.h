#ifndef MINIMUM_GENETIC_MUTATION_H
#define MINIMUM_GENETIC_MUTATION_H

/* Returns the fewest one-letter changes from start_gene to end_gene through genes of the bank, or -1. */
int min_mutation(const char *start_gene, const char *end_gene, char *const *bank, int n);

#endif
