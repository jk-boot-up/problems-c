#ifndef MIN_STACK_H
#define MIN_STACK_H

/* A stack of ints that knows its minimum. Only push and free may be called on an empty stack. */
typedef struct MinStack MinStack;

MinStack *min_stack_create(void);
void min_stack_push(MinStack *s, int val);
void min_stack_pop(MinStack *s);
int min_stack_top(const MinStack *s);
int min_stack_get_min(const MinStack *s);
void min_stack_free(MinStack *s);

#endif
