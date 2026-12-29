#ifndef RANGE_MODULE_H
#define RANGE_MODULE_H

#include <stdbool.h>

/* A set of numbers that is changed by whole ranges from left up to, but without, right. Release it with range_module_free. */
typedef struct RangeModule RangeModule;

RangeModule *range_module_create(void);
void range_module_add(RangeModule *m, int left, int right);
/* Returns whether all numbers of the range are in the set. */
bool range_module_query(const RangeModule *m, int left, int right);
void range_module_remove(RangeModule *m, int left, int right);
void range_module_free(RangeModule *m);

#endif
