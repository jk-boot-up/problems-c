#ifndef LEMONADE_CHANGE_H
#define LEMONADE_CHANGE_H

#include <stdbool.h>

/* Each customer buys a lemonade for 5 with a bill of 5, 10 or 20. Returns whether all can get their change. */
bool lemonade_change(const int *bills, int n);

#endif
