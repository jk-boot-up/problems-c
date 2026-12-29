#ifndef NUMBER_OF_ATOMS_H
#define NUMBER_OF_ATOMS_H

/*
 * Returns the elements of a chemical formula in alphabetical order, each followed by its number of atoms if there are more
 * than one. The caller frees the result.
 */
char *count_of_atoms(const char *formula);

#endif
