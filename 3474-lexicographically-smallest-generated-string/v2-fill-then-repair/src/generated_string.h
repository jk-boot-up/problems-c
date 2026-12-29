#ifndef GENERATED_STRING_H
#define GENERATED_STRING_H

/*
 * Returns the smallest word of n + m - 1 small letters (n and m are the lengths of str1 and str2) in which the part of
 * length m from index i on equals str2 exactly where str1[i] is 'T', not 'F'. Returns "" if there is none. The caller frees
 * the result.
 */
char *generate_string(const char *str1, const char *str2);

#endif
