#ifndef ADD_TO_ARRAY_FORM_H
#define ADD_TO_ARRAY_FORM_H

#include "vec.h"

/* num holds the n digits of a number. Returns the digits of this number plus k >= 0. The caller frees them. */
Vec add_to_array_form(const int *num, int n, int k);

#endif
