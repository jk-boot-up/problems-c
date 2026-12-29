#ifndef FRACTION_TO_DECIMAL_H
#define FRACTION_TO_DECIMAL_H

/* Returns the decimal form of a fraction; digits that repeat forever stand in brackets. The caller frees it. */
char *fraction_to_decimal(int numerator, int denominator);

#endif
