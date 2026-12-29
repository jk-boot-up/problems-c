#ifndef CUSTOM_STACK_H
#define CUSTOM_STACK_H

/* A stack with a limited size whose lowest values can be increased. Release it with custom_stack_free. */
typedef struct CustomStack CustomStack;

CustomStack *custom_stack_create(int max_size);
/* Does nothing if the stack is full. */
void custom_stack_push(CustomStack *s, int x);
/* Returns -1 if the stack is empty. */
int custom_stack_pop(CustomStack *s);
/* Adds val to the k lowest values, or to all if there are fewer. */
void custom_stack_increment(CustomStack *s, int k, int val);
void custom_stack_free(CustomStack *s);

#endif
