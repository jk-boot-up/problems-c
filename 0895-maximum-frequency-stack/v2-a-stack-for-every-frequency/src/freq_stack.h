#ifndef FREQ_STACK_H
#define FREQ_STACK_H

/* A stack that returns the most frequent value first. Release it with freq_stack_free. */
typedef struct FreqStack FreqStack;

FreqStack *freq_stack_create(void);
void freq_stack_push(FreqStack *s, int val);
/* Removes and returns the most frequent value, the latest one if several. The stack must not be empty. */
int freq_stack_pop(FreqStack *s);
void freq_stack_free(FreqStack *s);

#endif
